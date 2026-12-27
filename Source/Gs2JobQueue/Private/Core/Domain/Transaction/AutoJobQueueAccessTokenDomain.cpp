/*
* Copyright 2016 Game Server Services, Inc. or its affiliates. All Rights
* Reserved.
*
* Licensed under the Apache License, Version 2.0 (the "License").
* You may not use this file except in compliance with the License.
* A copy of the License is located at
*
*  http://www.apache.org/licenses/LICENSE-2.0
*
* or in the "license" file accompanying this file. This file is distributed
* on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either
* express or implied. See the License for the specific language governing
* permissions and limitations under the License.
*/

#include "../Public/Core/Domain/Transaction/AutoJobQueueAccessTokenDomain.h"

#include "JobScriptTransactionResults.h"
#include "Core/Domain/Gs2.h"
#include "JobQueue/Domain/Gs2JobQueue.h"
#include "Core/Model/Gs2ErrorResolver.h"
#include "Misc/ScopeLock.h"

namespace Gs2::Core::Domain
{
	TMap<FString, FDateTime> FAutoJobQueueAccessTokenDomain::Handled;
	FCriticalSection FAutoJobQueueAccessTokenDomain::HandledMutex;

	bool FAutoJobQueueAccessTokenDomain::MarkHandled()
	{
		FScopeLock Lock(&HandledMutex);
		const auto Now = FDateTime::Now();
		for (auto It = Handled.CreateIterator(); It; ++It)
		{
			if (It.Value() <= Now)
			{
				It.RemoveCurrent();
			}
		}
		if (Handled.Contains(JobName))
		{
			return true;
		}
		Handled.Add(JobName, Now + FTimespan::FromMinutes(3));
		return false;
	}
	
	FTransactionAccessTokenDomainPtr FAutoJobQueueAccessTokenDomain::HandleResult(
		const Gs2::JobQueue::Model::FJobPtr& Job,
		const Gs2::JobQueue::Model::FJobResultBodyPtr& Result,
		Gs2::Core::Model::FGs2ErrorPtr& Error
	)
	{
		const bool bSkipCallback = MarkHandled();

		if (!bSkipCallback) {
			Gs2->JobQueueDomain->JobQueueExecutedEventHandler(
				Job,
				Result,
				AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
			);
		}
            
		TSharedPtr<FJsonObject> ResultModelJson;
		if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(*Result->GetResult());
			!FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
		{
			return nullptr;
		}
		Error = ApplyJobScriptTransactionResults(
			Gs2,
			ResultModelJson,
			AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>(),
			bSkipCallback
		);
		if (Error.IsValid())
		{
			return nullptr;
		}
		auto NextTransactions = MakeShared<TArray<FTransactionAccessTokenDomainPtr>>();
		if (Job->GetScriptId()->EndsWith("push_by_user_id")) {
			NextTransactions->Add(NewJobQueueDomain(
				Gs2::JobQueue::Result::FPushByUserIdResult::FromJson(ResultModelJson)
			));
		}

		if (ResultModelJson->HasField(ANSI_TO_TCHAR("autoRunStampSheet"))) {
			NextTransactions->Add(NewTransactionDomain(
				ResultModelJson->HasField(ANSI_TO_TCHAR("autoRunStampSheet")) && ResultModelJson->GetBoolField(ANSI_TO_TCHAR("autoRunStampSheet")),
				ResultModelJson->HasField(ANSI_TO_TCHAR("transactionId")) ? ResultModelJson->GetStringField(ANSI_TO_TCHAR("transactionId")) : FString(""),
				ResultModelJson->HasField(ANSI_TO_TCHAR("stampSheet")) ? ResultModelJson->GetStringField(ANSI_TO_TCHAR("stampSheet")) : FString(""),
				ResultModelJson->HasField(ANSI_TO_TCHAR("stampSheetEncryptionKeyId")) ? ResultModelJson->GetStringField(ANSI_TO_TCHAR("stampSheetEncryptionKeyId")) : FString(""),
				ResultModelJson->HasField(ANSI_TO_TCHAR("atomicCommit")) ? ResultModelJson->GetBoolField(ANSI_TO_TCHAR("atomicCommit")) : false,
				ResultModelJson->HasField(ANSI_TO_TCHAR("transactionResult")) ? Gs2::Core::Model::FTransactionResult::FromJson(ResultModelJson->GetObjectField(ANSI_TO_TCHAR("transactionResult"))) : nullptr
			));
		}
		
		if (NextTransactions->Num() > 0) {
			return MakeShared<FTransactionAccessTokenDomain>(
				Gs2,
				NewJobQueueDomain,
				NewTransactionDomain,
				Dispatch,
				AccessToken,
				NextTransactions
			);
		}

		return nullptr;
	}

	FAutoJobQueueAccessTokenDomain::FAutoJobQueueAccessTokenDomain(
		const FGs2Ptr& Gs2,
		const TFunction<TSharedPtr<FTransactionAccessTokenDomain>(
			const Gs2::JobQueue::Result::FPushByUserIdResultPtr& Result
		)>& NewJobQueueDomain,
		const TFunction<TSharedPtr<FTransactionAccessTokenDomain>(
			bool bAutoRun,
			FString TransactionId,
			FString StampSheet,
			FString StampSheetEncryptionKeyId,
			bool bAtomicCommit,
			Gs2::Core::Model::FTransactionResultPtr TransactionResult
		)>& NewTransactionDomain,
		const TFunction<Gs2::Core::Model::FGs2ErrorPtr(
			const Gs2::Auth::Model::FAccessTokenPtr& AccessToken
		)>& Dispatch,
		const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
		const FString NamespaceName,
		const FString JobName
	):
		FTransactionAccessTokenDomain(
			Gs2,
			NewJobQueueDomain,
			NewTransactionDomain,
			Dispatch,
			AccessToken,
			nullptr
		),
		NamespaceName(NamespaceName),
		JobName(JobName)
	{
            
	}

	FAutoJobQueueAccessTokenDomain::FAutoJobQueueAccessTokenDomain(
		const FAutoJobQueueAccessTokenDomain& From
	):
		FTransactionAccessTokenDomain(
			From.Gs2,
			From.NewJobQueueDomain,
			From.NewTransactionDomain,
			From.Dispatch,
			From.AccessToken,
			nullptr
		),
		NamespaceName(From.NamespaceName),
		JobName(From.JobName)
	{
	}

	Gs2::Core::Model::FGs2ErrorPtr FAutoJobQueueAccessTokenDomain::WaitImpl(
		const bool All,
		TSharedPtr<TSharedPtr<FTransactionAccessTokenDomain>> Result
	)
	{
		const auto Begin = FDateTime::Now();
	RETRY:
		if (FDateTime::Now() - Begin > FTimespan::FromSeconds(10)) {
			return MakeShared<Gs2::Core::Model::FUnknownError>(
				[]
				{
					auto Arr = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
					Arr->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(
						"unknown",
						"Failed to retrieve transaction results, either because there is some failure in GS2, or the GS2-Gateway used to notify the GS2-Distributor used to execute the transaction is not yet configured, or the GS2-Gateway has a user ID to receive notifications The configuration API may not have been invoked.",
						""
					));
					return Arr;
				}()
			);
		}
		const auto Future = Gs2->JobQueue->Namespace(
			NamespaceName
		)->AccessToken(
			AccessToken
		)->Job(
			JobName
		)->JobResult()->Model();
		Future->StartSynchronousTask();
		if (Future->GetTask().IsError())
		{
			return Future->GetTask().Error();
		}
		auto FutureResult = Future->GetTask().Result();
		if (!FutureResult.IsValid()) {
			FPlatformProcess::Sleep(0.01f);

			const auto Future2 = Gs2->JobQueue->Dispatch(AccessToken);
			Future2->StartSynchronousTask();
			if (Future2->GetTask().IsError())
			{
				return Future2->GetTask().Error();
			}
			goto RETRY;
		}

		const auto StatusCode = FutureResult->GetStatusCode();
		if (!StatusCode.IsSet() || StatusCode.Get(0) / 100 != 2)
		{
			return Gs2::Core::Model::FGs2ErrorResolver::ResolveJobScript(
				FutureResult->GetScriptId().Get(FString()),
				Gs2::Core::Model::FGs2Error::FromResponse(
					StatusCode.Get(0), FutureResult->GetResult().Get(FString())
				)
			);
		}

		Gs2::Core::Model::FGs2ErrorPtr HandleError;
		const auto Transaction = HandleResult(
			MakeShared<Gs2::JobQueue::Model::FJob>()
				->WithJobId(FutureResult->GetJobId())
				->WithName(Gs2::JobQueue::Model::FJob::GetJobNameFromGrn(*FutureResult->GetJobId()))
				->WithUserId(Gs2::JobQueue::Model::FJob::GetUserIdFromGrn(*FutureResult->GetJobId()))
				->WithScriptId(FutureResult->GetScriptId())
				->WithArgs(FutureResult->GetArgs()),
			MakeShared<Gs2::JobQueue::Model::FJobResultBody>()
				->WithTryNumber(FutureResult->GetTryNumber())
				->WithStatusCode(FutureResult->GetStatusCode())
				->WithResult(FutureResult->GetResult()),
			HandleError
		);
		if (HandleError.IsValid())
		{
			return HandleError;
		}
		if (All && Transaction.IsValid()) {
			const auto Future3 = Transaction->Wait(true);
			Future3->StartSynchronousTask();
			if (Future3->GetTask().IsError())
			{
				return Future3->GetTask().Error();
			}
			*Result = nullptr;
			return nullptr;
		}
		*Result = Transaction;
		return nullptr;
	}

	TSharedPtr<FAsyncTask<FTransactionAccessTokenDomain::FWaitTask>> FAutoJobQueueAccessTokenDomain::Wait(
		bool All
	)
	{
		return Gs2::Core::Util::New<FAsyncTask<FWaitTask>>(this->AsShared(), [this, All](
			TSharedPtr<TSharedPtr<FTransactionAccessTokenDomain>> Result
		) {
			return WaitImpl(All, Result);
		});
	}

	TOptional<FString> FAutoJobQueueAccessTokenDomain::GetJobName() const
	{
		return JobName;
	}
}
