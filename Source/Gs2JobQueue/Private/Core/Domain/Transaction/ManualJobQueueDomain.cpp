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

#include "../Public/Core/Domain/Transaction/ManualJobQueueDomain.h"

#include "JobScriptTransactionResults.h"
#include "Core/Domain/Gs2.h"
#include "JobQueue/Domain/Gs2JobQueue.h"
#include "JobQueue/Request/RunByUserIdRequest.h"
#include "Core/Model/Gs2ErrorResolver.h"

namespace
{
    Gs2::Core::Model::FGs2ErrorPtr InvalidResultError()
    {
        return MakeShared<Gs2::Core::Model::FUnknownError>(
            MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>()
        );
    }
}

namespace Gs2::Core::Domain
{
	FTransactionDomainPtr FManualJobQueueDomain::HandleResult(
		const Gs2::JobQueue::Model::FJobPtr& Job,
		const Gs2::JobQueue::Model::FJobResultBodyPtr& Result,
		Gs2::Core::Model::FGs2ErrorPtr& Error
	)
	{
		TSharedPtr<FJsonObject> ResultModelJson;
		if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(*Result->GetResult());
			!FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
		{
			return nullptr;
		}
		Error = ApplyJobScriptTransactionResults(
			Gs2,
			ResultModelJson,
			TOptional<int32>(),
			false
		);
		if (Error.IsValid())
		{
			return nullptr;
		}
		auto NextTransactions = MakeShared<TArray<FTransactionDomainPtr>>();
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
				ResultModelJson->HasField(ANSI_TO_TCHAR("atomicCommit")) && ResultModelJson->GetBoolField(ANSI_TO_TCHAR("atomicCommit")),
				ResultModelJson->HasField(ANSI_TO_TCHAR("transactionResult")) ? Gs2::Core::Model::FTransactionResult::FromJson(ResultModelJson->GetObjectField(ANSI_TO_TCHAR("transactionResult"))) : nullptr
			));
		}

		if (NextTransactions->Num() > 0) {
			return MakeShared<FTransactionDomain>(
				Gs2,
				NewJobQueueDomain,
				NewTransactionDomain,
				UserId,
				NextTransactions
			);
		}

		return nullptr;
	}

	FManualJobQueueDomain::FManualJobQueueDomain(
		const FGs2Ptr& Gs2,
		const TFunction<TSharedPtr<FTransactionDomain>(
			const Gs2::JobQueue::Result::FPushByUserIdResultPtr& Result
		)>& NewJobQueueDomain,
		const TFunction<TSharedPtr<FTransactionDomain>(
			bool bAutoRun,
			FString TransactionId,
			FString StampSheet,
			FString StampSheetEncryptionKeyId,
			bool bAtomicCommit,
			Gs2::Core::Model::FTransactionResultPtr TransactionResult
		)>& NewTransactionDomain,
		const FString UserId,
		const FString NamespaceName,
		const FString JobName
	):
		FTransactionDomain(
			Gs2,
			NewJobQueueDomain,
			NewTransactionDomain,
			UserId,
			nullptr
		),
		NamespaceName(NamespaceName),
		JobName(JobName)
	{
            
	}

	FManualJobQueueDomain::FManualJobQueueDomain(
		const FManualJobQueueDomain& From
	):
		FTransactionDomain(
			From.Gs2,
			From.NewJobQueueDomain,
			From.NewTransactionDomain,
			From.UserId,
			nullptr
		),
		NamespaceName(From.NamespaceName),
		JobName(From.JobName)
	{
	}

	Gs2::Core::Model::FGs2ErrorPtr FManualJobQueueDomain::WaitImpl(
		const bool All,
		TSharedPtr<TSharedPtr<FTransactionDomain>> Result
	)
	{
		RETRY:
		const auto Future = Gs2->JobQueue->Namespace(
			NamespaceName
		)->User(
			UserId
		)->Run(
			MakeShared<Gs2::JobQueue::Request::FRunByUserIdRequest>()
		);
		Future->StartSynchronousTask();
		if (Future->GetTask().IsError())
		{
			return Future->GetTask().Error();
		}
		const auto FutureResult = Future->GetTask().Result();
		if (!FutureResult.IsValid()) {
			return InvalidResultError();
		}
		if (!FutureResult->JobName.IsSet()) {
			return nullptr;
		}
		auto Job = FutureResult->Item;
		if (!Job.IsValid()) {
			return nullptr;
		}
		const auto JobResult = FutureResult->GetResult();
		if (!JobResult.IsValid() || !JobResult->GetResult().IsSet()) {
			return InvalidResultError();
		}
		const auto StatusCode = JobResult->GetStatusCode();
		if (!StatusCode.IsSet() || StatusCode.Get(0) / 100 != 2) {
			return Gs2::Core::Model::FGs2ErrorResolver::ResolveJobScript(
				Job->GetScriptId().Get(FString()),
				Gs2::Core::Model::FGs2Error::FromResponse(
					StatusCode.Get(0), JobResult->GetResult().Get(FString())
				)
			);
		}
		if (Job->GetScriptId().IsSet() && Job->GetScriptId()->EndsWith("push_by_user_id"))
		{
			TSharedPtr<FJsonObject> ResultModelJson;
			if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(*JobResult->GetResult());
				!FJsonSerializer::Deserialize(JsonReader, ResultModelJson) || !ResultModelJson.IsValid())
			{
				return InvalidResultError();
			}
			const auto PushResult = Gs2::JobQueue::Result::FPushByUserIdResult::FromJson(ResultModelJson);
			if (!PushResult.IsValid() || !PushResult->GetItems().IsValid())
			{
				return InvalidResultError();
			}
			for (const auto& Item : *PushResult->GetItems())
			{
				if (!Item.IsValid() || !Item->GetJobId().IsSet())
				{
					return InvalidResultError();
				}
				if (!Gs2::JobQueue::Model::FJob::GetNamespaceNameFromGrn(*Item->GetJobId()).IsSet() ||
					!Gs2::JobQueue::Model::FJob::GetJobNameFromGrn(*Item->GetJobId()).IsSet())
				{
					return InvalidResultError();
				}
			}
		}
		if (Job->GetName() != JobName) {
			Gs2::Core::Model::FGs2ErrorPtr HandleError;
			const auto Transaction = HandleResult(Job, JobResult, HandleError);
			if (HandleError.IsValid())
			{
				return HandleError;
			}
			if (Transaction.IsValid()) {
				const auto Future3 = Transaction->Wait(true);
				Future3->StartSynchronousTask();
				if (Future3->GetTask().IsError())
				{
					return Future3->GetTask().Error();
				}
			}
			if (FutureResult->GetIsLastJob().Get(true)) {
				return nullptr;
			}
			goto RETRY;
		}

		Gs2::Core::Model::FGs2ErrorPtr HandleError;
		const auto Transaction = HandleResult(Job, JobResult, HandleError);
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

	TSharedPtr<FAsyncTask<FTransactionDomain::FWaitTask>> FManualJobQueueDomain::Wait(bool All)
	{
		return Gs2::Core::Util::New<FAsyncTask<FWaitTask>>(this->AsShared(), [this, All](
			TSharedPtr<TSharedPtr<FTransactionDomain>> Result
		) {
			return WaitImpl(All, Result);
		});
	}
}
