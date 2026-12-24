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
 *
 * deny overwrite
 */

#if defined(_MSC_VER)
#pragma warning (push)
#pragma warning (disable: 4458) // Declaration hides class member
#elif defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wshadow" // declaration shadows a field of
#endif

#include "Account/Domain/Model/Account.h"
#include "Account/Domain/Model/Namespace.h"
#include "Account/Domain/Model/Account.h"
#include "Account/Domain/Model/AccountAccessToken.h"
#include "Account/Domain/Model/TakeOver.h"
#include "Account/Domain/Model/TakeOverAccessToken.h"
#include "Account/Domain/Model/PlatformId.h"
#include "Account/Domain/Model/PlatformIdAccessToken.h"
#include "Account/Domain/Model/DataOwner.h"
#include "Account/Domain/Model/DataOwnerAccessToken.h"
#include "Account/Domain/Model/RevocationResult.h"
#include "Account/Domain/Model/TakeOverTypeModel.h"
#include "Account/Domain/Model/TakeOverTypeModelMaster.h"
#include "Account/Domain/Model/CurrentModelMaster.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionDomain.h"
#include "Account/Error/BannedInfinityError.h"
#include "Account/Model/Cache/Account.h"
#include "Account/Model/Cache/TakeOver.h"

namespace Gs2::Account::Domain::Model
{

    FAccountDomain::FAccountDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const Account::Domain::FGs2AccountDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const TOptional<FString> UserId
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::Account::FGs2AccountRestClient>(Gs2->RestSession)),
        NamespaceName(NamespaceName),
        UserId(UserId),
        ParentKey(Gs2::Account::Domain::Model::FNamespaceDomain::CreateCacheParentKey(
            NamespaceName,
            "Account"
        ))
    {
    }

    FAccountDomain::FAccountDomain(
        const FAccountDomain& From
    ):
        Gs2(From.Gs2),
        Service(From.Service),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        UserId(From.UserId),
        ParentKey(From.ParentKey)
    {

    }

    FAccountDomain::FUpdateTimeOffsetTask::FUpdateTimeOffsetTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FUpdateTimeOffsetRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FUpdateTimeOffsetTask::FUpdateTimeOffsetTask(
        const FUpdateTimeOffsetTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FUpdateTimeOffsetTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->UpdateTimeOffset(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel->GetItem() != nullptr)
        {
            const auto Key = Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(
                ResultModel->GetItem()->GetUserId()
            );
            Self->Gs2->Cache->Put(
                Gs2::Account::Model::FAccount::TypeName,
                Self->ParentKey,
                Key,
                ResultModel->GetItem(),
                FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
            );
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FUpdateTimeOffsetTask>> FAccountDomain::UpdateTimeOffset(
        Request::FUpdateTimeOffsetRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FUpdateTimeOffsetTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FUpdateBannedTask::FUpdateBannedTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FUpdateBannedRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FUpdateBannedTask::FUpdateBannedTask(
        const FUpdateBannedTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FUpdateBannedTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->UpdateBanned(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel->GetItem() != nullptr)
        {
            const auto Key = Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(
                ResultModel->GetItem()->GetUserId()
            );
            Self->Gs2->Cache->Put(
                Gs2::Account::Model::FAccount::TypeName,
                Self->ParentKey,
                Key,
                ResultModel->GetItem(),
                FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
            );
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FUpdateBannedTask>> FAccountDomain::UpdateBanned(
        Request::FUpdateBannedRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FUpdateBannedTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FAddBanTask::FAddBanTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FAddBanRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FAddBanTask::FAddBanTask(
        const FAddBanTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FAddBanTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->AddBan(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel->GetItem() != nullptr)
        {
            const auto Key = Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(
                ResultModel->GetItem()->GetUserId()
            );
            Self->Gs2->Cache->Put(
                Gs2::Account::Model::FAccount::TypeName,
                Self->ParentKey,
                Key,
                ResultModel->GetItem(),
                FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
            );
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FAddBanTask>> FAccountDomain::AddBan(
        Request::FAddBanRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FAddBanTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FRemoveBanTask::FRemoveBanTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FRemoveBanRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FRemoveBanTask::FRemoveBanTask(
        const FRemoveBanTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FRemoveBanTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->RemoveBan(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel->GetItem() != nullptr)
        {
            const auto Key = Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(
                ResultModel->GetItem()->GetUserId()
            );
            Self->Gs2->Cache->Put(
                Gs2::Account::Model::FAccount::TypeName,
                Self->ParentKey,
                Key,
                ResultModel->GetItem(),
                FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
            );
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FRemoveBanTask>> FAccountDomain::RemoveBan(
        Request::FRemoveBanRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FRemoveBanTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FGetTask::FGetTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FGetAccountRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FGetTask::FGetTask(
        const FGetTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FGetTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Model::FAccount>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->GetAccount(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        *Result = ResultModel->GetItem();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FGetTask>> FAccountDomain::Get(
        Request::FGetAccountRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FGetTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FDeleteTask::FDeleteTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FDeleteAccountRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FDeleteTask::FDeleteTask(
        const FDeleteTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FDeleteTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->DeleteAccount(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            if (!Future->GetTask().Error()->IsChildOf(Gs2::Core::Model::FNotFoundError::Class))
            {
                return Future->GetTask().Error();
            }
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetItem() != nullptr)
            {
                const auto Key = Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(
                    ResultModel->GetItem()->GetUserId()
                );
                Self->Gs2->Cache->Delete(
                    Gs2::Account::Model::FAccount::TypeName,
                    Self->ParentKey,
                    Key
                );
            }
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FDeleteTask>> FAccountDomain::Delete(
        Request::FDeleteAccountRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FAuthenticationTask::FAuthenticationTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FAuthenticationRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FAuthenticationTask::FAuthenticationTask(
        const FAuthenticationTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FAuthenticationTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->Authentication(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            if (Future->GetTask().Error()->Type() == Gs2::Account::Error::FBannedInfinityError::TypeString)
            {
                TSharedPtr<Gs2::Account::Model::FAccount> CachedAccount;
                Self->Gs2->Cache->TryGet<Gs2::Account::Model::FAccount>(
                    Self->ParentKey,
                    Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(Self->UserId),
                    &CachedAccount
                );
                if (CachedAccount != nullptr)
                {
                    Self->BanStatuses = CachedAccount->GetBanStatuses();
                }
                *Result = Self;
                return nullptr;
            }
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel->GetItem() != nullptr)
        {
            const auto Key = Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(
                ResultModel->GetItem()->GetUserId()
            );
            Self->Gs2->Cache->Put(
                Gs2::Account::Model::FAccount::TypeName,
                Self->ParentKey,
                Key,
                ResultModel->GetItem(),
                FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
            );
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetBanStatuses() != nullptr)
            {
                Domain->BanStatuses = ResultModel->GetBanStatuses();
            }
            if (ResultModel->GetBody().IsSet())
            {
                Domain->Body = *ResultModel->GetBody();
            }
            if (ResultModel->GetSignature().IsSet())
            {
                Domain->Signature = *ResultModel->GetSignature();
            }
        }

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FAuthenticationTask>> FAccountDomain::Authentication(
        Request::FAuthenticationRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FAuthenticationTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FRequestDeletionTask::FRequestDeletionTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FRequestDeletionByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FRequestDeletionTask::FRequestDeletionTask(
        const FRequestDeletionTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FRequestDeletionTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->RequestDeletionByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

            if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
            {

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !(ResultModel->GetItem()->GetUserId()).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::Account::Model::Cache::FAccountCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            TOptional<int32>(),
            ResultModel->GetItem()
        );
            }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FRequestDeletionTask>> FAccountDomain::RequestDeletion(
        Request::FRequestDeletionByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FRequestDeletionTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FCancelDeletionTask::FCancelDeletionTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FCancelDeletionRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FCancelDeletionTask::FCancelDeletionTask(
        const FCancelDeletionTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FCancelDeletionTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->CancelDeletion(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

            if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
            {

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !(ResultModel->GetItem()->GetUserId()).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::Account::Model::Cache::FAccountCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            TOptional<int32>(),
            ResultModel->GetItem()
        );
            }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FCancelDeletionTask>> FAccountDomain::CancelDeletion(
        Request::FCancelDeletionRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCancelDeletionTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FCancelDeletionByUserIdTask::FCancelDeletionByUserIdTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FCancelDeletionByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FCancelDeletionByUserIdTask::FCancelDeletionByUserIdTask(
        const FCancelDeletionByUserIdTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FCancelDeletionByUserIdTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->CancelDeletionByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

            if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
            {

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !(ResultModel->GetItem()->GetUserId()).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::Account::Model::Cache::FAccountCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            TOptional<int32>(),
            ResultModel->GetItem()
        );
            }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FCancelDeletionByUserIdTask>> FAccountDomain::CancelDeletionByUserId(
        Request::FCancelDeletionByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCancelDeletionByUserIdTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FExecuteDeletionTask::FExecuteDeletionTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FExecuteDeletionByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FExecuteDeletionTask::FExecuteDeletionTask(
        const FExecuteDeletionTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FExecuteDeletionTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->ExecuteDeletionByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

            if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
            {

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !(ResultModel->GetItem()->GetUserId()).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::Account::Model::Cache::FAccountCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            TOptional<int32>(),
            ResultModel->GetItem()
        );
            }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FExecuteDeletionTask>> FAccountDomain::ExecuteDeletion(
        Request::FExecuteDeletionByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FExecuteDeletionTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FIssueTakeOverCodeTask::FIssueTakeOverCodeTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FIssueTakeOverCodeByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FIssueTakeOverCodeTask::FIssueTakeOverCodeTask(
        const FIssueTakeOverCodeTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FIssueTakeOverCodeTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FTakeOverDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->IssueTakeOverCodeByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

            if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
            {

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::Account::Model::Cache::FTakeOverCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
            ResultModel->GetItem()->GetType().Get(int32{}),
            TOptional<int32>(),
            ResultModel->GetItem()
        );
            }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = MakeShared<Gs2::Account::Domain::Model::FTakeOverDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            ResultModel->GetItem()->GetType()
        );
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetPassword().IsSet())
            {
                Domain->Password = *ResultModel->GetPassword();
            }
        }

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FIssueTakeOverCodeTask>> FAccountDomain::IssueTakeOverCode(
        Request::FIssueTakeOverCodeByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FIssueTakeOverCodeTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FCreateTakeOverOpenIdConnectAndTask::FCreateTakeOverOpenIdConnectAndTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FCreateTakeOverOpenIdConnectAndByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FCreateTakeOverOpenIdConnectAndTask::FCreateTakeOverOpenIdConnectAndTask(
        const FCreateTakeOverOpenIdConnectAndTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FCreateTakeOverOpenIdConnectAndTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FTakeOverDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->CreateTakeOverOpenIdConnectAndByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel->GetItem() != nullptr)
        {
            const auto Key = Gs2::Account::Domain::Model::FTakeOverDomain::CreateCacheKey(
                ResultModel->GetItem()->GetType()
            );
            Self->Gs2->Cache->Put(
                Gs2::Account::Model::FTakeOver::TypeName,
                Self->ParentKey,
                Key,
                ResultModel->GetItem(),
                FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
            );
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = MakeShared<Gs2::Account::Domain::Model::FTakeOverDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel->GetItem() != nullptr ? ResultModel->GetItem()->GetUserId() : TOptional<FString>(),
            ResultModel->GetItem() != nullptr ? ResultModel->GetItem()->GetType() : TOptional<int32>()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FCreateTakeOverOpenIdConnectAndTask>> FAccountDomain::CreateTakeOverOpenIdConnectAnd(
        Request::FCreateTakeOverOpenIdConnectAndByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCreateTakeOverOpenIdConnectAndTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FUpdateTakeOverOpenIdConnectTask::FUpdateTakeOverOpenIdConnectTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FUpdateTakeOverOpenIdConnectByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FUpdateTakeOverOpenIdConnectTask::FUpdateTakeOverOpenIdConnectTask(
        const FUpdateTakeOverOpenIdConnectTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FUpdateTakeOverOpenIdConnectTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FTakeOverDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->UpdateTakeOverOpenIdConnectByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

            if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
            {

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::Account::Model::Cache::FTakeOverCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
            ResultModel->GetItem()->GetType().Get(int32{}),
            TOptional<int32>(),
            ResultModel->GetItem()
        );
            }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = MakeShared<Gs2::Account::Domain::Model::FTakeOverDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            ResultModel->GetItem()->GetType()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FUpdateTakeOverOpenIdConnectTask>> FAccountDomain::UpdateTakeOverOpenIdConnect(
        Request::FUpdateTakeOverOpenIdConnectByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FUpdateTakeOverOpenIdConnectTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FDeleteTakeOverByUserIdentifierTask::FDeleteTakeOverByUserIdentifierTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FDeleteTakeOverByUserIdentifierRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FDeleteTakeOverByUserIdentifierTask::FDeleteTakeOverByUserIdentifierTask(
        const FDeleteTakeOverByUserIdentifierTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FDeleteTakeOverByUserIdentifierTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FTakeOverDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName);
        const auto Future = Self->Client->DeleteTakeOverByUserIdentifier(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            if (!Future->GetTask().Error()->IsChildOf(Gs2::Core::Model::FNotFoundError::Class))
            {
                return Future->GetTask().Error();
            }
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetItem() != nullptr)
            {
                const auto Key = Gs2::Account::Domain::Model::FTakeOverDomain::CreateCacheKey(
                    ResultModel->GetItem()->GetType()
                );
                Self->Gs2->Cache->Delete(
                    Gs2::Account::Model::FTakeOver::TypeName,
                    Self->ParentKey,
                    Key
                );
            }
            Self->Gs2->Cache->ClearListCache(
                Gs2::Account::Model::FTakeOver::TypeName,
                Self->ParentKey
            );
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = MakeShared<Gs2::Account::Domain::Model::FTakeOverDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel != nullptr && ResultModel->GetItem() != nullptr ? ResultModel->GetItem()->GetUserId() : TOptional<FString>(),
            ResultModel != nullptr && ResultModel->GetItem() != nullptr ? ResultModel->GetItem()->GetType() : TOptional<int32>()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FDeleteTakeOverByUserIdentifierTask>> FAccountDomain::DeleteTakeOverByUserIdentifier(
        Request::FDeleteTakeOverByUserIdentifierRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteTakeOverByUserIdentifierTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FDeleteTakeOverTask::FDeleteTakeOverTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FDeleteTakeOverByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FDeleteTakeOverTask::FDeleteTakeOverTask(
        const FDeleteTakeOverTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FDeleteTakeOverTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FTakeOverDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->DeleteTakeOverByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            if (!Future->GetTask().Error()->IsChildOf(Gs2::Core::Model::FNotFoundError::Class))
            {
                return Future->GetTask().Error();
            }
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetItem() != nullptr)
            {
                const auto Key = Gs2::Account::Domain::Model::FTakeOverDomain::CreateCacheKey(
                    ResultModel->GetItem()->GetType()
                );
                Self->Gs2->Cache->Delete(
                    Gs2::Account::Model::FTakeOver::TypeName,
                    Self->ParentKey,
                    Key
                );
            }
            Self->Gs2->Cache->ClearListCache(
                Gs2::Account::Model::FTakeOver::TypeName,
                Self->ParentKey
            );
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = MakeShared<Gs2::Account::Domain::Model::FTakeOverDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel != nullptr && ResultModel->GetItem() != nullptr ? ResultModel->GetItem()->GetUserId() : TOptional<FString>(),
            ResultModel != nullptr && ResultModel->GetItem() != nullptr ? ResultModel->GetItem()->GetType() : TOptional<int32>()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FDeleteTakeOverTask>> FAccountDomain::DeleteTakeOver(
        Request::FDeleteTakeOverByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteTakeOverTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FGetAuthorizationUrlTask::FGetAuthorizationUrlTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FGetAuthorizationUrlRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FGetAuthorizationUrlTask::FGetAuthorizationUrlTask(
        const FGetAuthorizationUrlTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FGetAuthorizationUrlTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName);
        const auto Future = Self->Client->GetAuthorizationUrl(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetAuthorizationUrl().IsSet())
            {
                Self->AuthorizationUrl = Domain->AuthorizationUrl = ResultModel->GetAuthorizationUrl();
            }
        }
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FGetAuthorizationUrlTask>> FAccountDomain::GetAuthorizationUrl(
        Request::FGetAuthorizationUrlRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FGetAuthorizationUrlTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FDeleteDataOwnerTask::FDeleteDataOwnerTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FDeleteDataOwnerByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FDeleteDataOwnerTask::FDeleteDataOwnerTask(
        const FDeleteDataOwnerTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FDeleteDataOwnerTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FDataOwnerDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName);
        const auto Future = Self->Client->DeleteDataOwnerByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            if (!Future->GetTask().Error()->IsChildOf(Gs2::Core::Model::FNotFoundError::Class))
            {
                return Future->GetTask().Error();
            }
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetItem() != nullptr)
            {
                const auto Key = Gs2::Account::Domain::Model::FDataOwnerDomain::CreateCacheKey(
                );
                Self->Gs2->Cache->Delete(
                    Gs2::Account::Model::FDataOwner::TypeName,
                    Self->ParentKey,
                    Key
                );
            }
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = MakeShared<Gs2::Account::Domain::Model::FDataOwnerDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel != nullptr && ResultModel->GetItem() != nullptr ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FDeleteDataOwnerTask>> FAccountDomain::DeleteDataOwner(
        Request::FDeleteDataOwnerByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteDataOwnerTask>>(this->AsShared(), Request);
    }

    FAccountDomain::FDeletePlatformIdTask::FDeletePlatformIdTask(
        const TSharedPtr<FAccountDomain>& Self,
        const Request::FDeletePlatformIdByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FAccountDomain::FDeletePlatformIdTask::FDeletePlatformIdTask(
        const FDeletePlatformIdTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FDeletePlatformIdTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FPlatformIdDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->DeletePlatformIdByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            if (!Future->GetTask().Error()->IsChildOf(Gs2::Core::Model::FNotFoundError::Class))
            {
                return Future->GetTask().Error();
            }
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetItem() != nullptr)
            {
                const auto Key = Gs2::Account::Domain::Model::FPlatformIdDomain::CreateCacheKey(
                    ResultModel->GetItem()->GetType()
                );
                Self->Gs2->Cache->Delete(
                    Gs2::Account::Model::FPlatformId::TypeName,
                    Self->ParentKey,
                    Key
                );
            }
            Self->Gs2->Cache->ClearListCache(
                Gs2::Account::Model::FPlatformId::TypeName,
                Self->ParentKey
            );
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = MakeShared<Gs2::Account::Domain::Model::FPlatformIdDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel != nullptr && ResultModel->GetItem() != nullptr ? ResultModel->GetItem()->GetUserId() : TOptional<FString>(),
            ResultModel != nullptr && ResultModel->GetItem() != nullptr ? ResultModel->GetItem()->GetType() : TOptional<int32>()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FDeletePlatformIdTask>> FAccountDomain::DeletePlatformId(
        Request::FDeletePlatformIdByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDeletePlatformIdTask>>(this->AsShared(), Request);
    }

    Gs2::Account::Domain::Iterator::FDescribeTakeOversByUserIdIteratorPtr FAccountDomain::TakeOvers(
        const TOptional<FString> TimeOffsetToken
    ) const
    {
        return MakeShared<Gs2::Account::Domain::Iterator::FDescribeTakeOversByUserIdIterator>(
            Gs2,
            Client,
            NamespaceName,
            UserId,
            TimeOffsetToken
        );
    }

    Gs2::Core::Domain::CallbackID FAccountDomain::SubscribeTakeOvers(
    TFunction<void()> Callback
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::Account::Model::FTakeOver::TypeName,
            Gs2::Account::Domain::Model::FAccountDomain::CreateCacheParentKey(
                NamespaceName,
                UserId,
                "TakeOver"
            ),
            Callback,
            Callback
        );
    }

    void FAccountDomain::UnsubscribeTakeOvers(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::Account::Model::FTakeOver::TypeName,
            Gs2::Account::Domain::Model::FAccountDomain::CreateCacheParentKey(
                NamespaceName,
                UserId,
                "TakeOver"
            ),
            CallbackID
        );
    }

    TSharedPtr<Gs2::Account::Domain::Model::FTakeOverDomain> FAccountDomain::TakeOver(
        const int32 Type
    )
    {
        return MakeShared<Gs2::Account::Domain::Model::FTakeOverDomain>(
            Gs2,
            Service,
            NamespaceName,
            UserId,
            Type
        );
    }

    TSharedPtr<Gs2::Account::Domain::Model::FDataOwnerDomain> FAccountDomain::DataOwner(
    )
    {
        return MakeShared<Gs2::Account::Domain::Model::FDataOwnerDomain>(
            Gs2,
            Service,
            NamespaceName,
            UserId
        );
    }

    Gs2::Account::Domain::Iterator::FDescribePlatformIdsByUserIdIteratorPtr FAccountDomain::PlatformIds(
        const TOptional<FString> TimeOffsetToken
    ) const
    {
        return MakeShared<Gs2::Account::Domain::Iterator::FDescribePlatformIdsByUserIdIterator>(
            Gs2,
            Client,
            NamespaceName,
            UserId,
            TimeOffsetToken
        );
    }

    Gs2::Core::Domain::CallbackID FAccountDomain::SubscribePlatformIds(
    TFunction<void()> Callback
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::Account::Model::FPlatformId::TypeName,
            Gs2::Account::Domain::Model::FAccountDomain::CreateCacheParentKey(
                NamespaceName,
                UserId,
                "PlatformId"
            ),
            Callback,
            Callback
        );
    }

    void FAccountDomain::UnsubscribePlatformIds(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::Account::Model::FPlatformId::TypeName,
            Gs2::Account::Domain::Model::FAccountDomain::CreateCacheParentKey(
                NamespaceName,
                UserId,
                "PlatformId"
            ),
            CallbackID
        );
    }

    TSharedPtr<Gs2::Account::Domain::Model::FPlatformIdDomain> FAccountDomain::PlatformId(
        const int32 Type
    )
    {
        return MakeShared<Gs2::Account::Domain::Model::FPlatformIdDomain>(
            Gs2,
            Service,
            NamespaceName,
            UserId,
            Type
        );
    }

    FString FAccountDomain::CreateCacheParentKey(
        TOptional<FString> NamespaceName,
        TOptional<FString> UserId,
        FString ChildType
    )
    {
        return FString("") +
            (NamespaceName.IsSet() ? *NamespaceName : "null") + ":" +
            (UserId.IsSet() ? *UserId : "null") + ":" +
            ChildType;
    }

    FString FAccountDomain::CreateCacheKey(
        TOptional<FString> UserId
    )
    {
        return FString("") +
            (UserId.IsSet() ? *UserId : "null");
    }

    FAccountDomain::FModelTask::FModelTask(
        const TSharedPtr<FAccountDomain> Self
    ): Self(Self)
    {

    }

    FAccountDomain::FModelTask::FModelTask(
        const FModelTask& From
    ): TGs2Future(From), Self(From.Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FAccountDomain::FModelTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Account::Model::FAccount>> Result
    )
    {
        const FString CacheKey = Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(
            Self->UserId
        );
        return Self->Gs2->Cache->ExecuteWithKeyLock(
            Gs2::Account::Model::FAccount::TypeName,
            Self->ParentKey,
            CacheKey,
            [this, Result, CacheKey]() -> Gs2::Core::Model::FGs2ErrorPtr
            {
                // ReSharper disable once CppLocalVariableMayBeConst
                TSharedPtr<Gs2::Account::Model::FAccount> Value;
                auto bCacheHit = Self->Gs2->Cache->TryGet<Gs2::Account::Model::FAccount>(
                    Self->ParentKey,
                    CacheKey,
                    &Value
                );
                if (!bCacheHit) {
                    const auto Future = Self->Get(
                        MakeShared<Gs2::Account::Request::FGetAccountRequest>()
                    );
                    Future->StartSynchronousTask();
                    if (Future->GetTask().IsError())
                    {
                        const auto Error = Future->GetTask().Error();
                        if (!Error.IsValid() || Error->Type() != Gs2::Core::Model::FNotFoundError::TypeString)
                        {
                            return Error;
                        }
                        Self->Gs2->Cache->Put(
                            Gs2::Account::Model::FAccount::TypeName,
                            Self->ParentKey,
                            CacheKey,
                            nullptr,
                            FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
                        );

                        if (!Error->GetErrors().IsValid() || Error->Count() == 0 || !Error->Detail(0).IsValid() || Error->Detail(0)->GetComponent() != "account")
                        {
                            return Error;
                        }
                    }
                    else
                    {
                        Value = Future->GetTask().Result();
                    }
                    Future->EnsureCompletion();
                }
                if (!bCacheHit)
                {
                    FGs2ObjectPtr ExistingObject;
                    const bool Existing = Self->Gs2->Cache->TryGet(
                        Gs2::Account::Model::FAccount::TypeName,
                        Self->ParentKey,
                        CacheKey,
                        &ExistingObject
                    );
                    if (!Existing || ExistingObject != Value)
                    {
                        Self->Gs2->Cache->Put(
                            Gs2::Account::Model::FAccount::TypeName,
                            Self->ParentKey,
                            CacheKey,
                            Value,
                            FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
                        );
                    }
                }

                *Result = Value;

                return nullptr;
            }
        );
    }

    TSharedPtr<FAsyncTask<FAccountDomain::FModelTask>> FAccountDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FAccountDomain::FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FAccountDomain::Subscribe(
        TFunction<void(Gs2::Account::Model::FAccountPtr)> Callback
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = Gs2;
        const TWeakPtr<Account::Domain::FGs2AccountDomain> WeakService = Service;
        const FString RegisteredParentKey = ParentKey;
        const TOptional<FString> QueryNamespaceName = NamespaceName;
        const TOptional<FString> QueryUserId = UserId;
        return Gs2->Cache->Subscribe(
            Gs2::Account::Model::FAccount::TypeName,
            ParentKey,
            Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(
                UserId
            ),
            [Callback](TSharedPtr<FGs2Object> obj)
            {
                Callback(StaticCastSharedPtr<Gs2::Account::Model::FAccount>(obj));
            },
            [WeakGs2, WeakService, RegisteredParentKey, QueryNamespaceName, QueryUserId]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid())
                {
                    return;
                }
                const auto Domain = MakeShared<FAccountDomain>(
                    Owner,
                    WeakService.Pin(),
                    QueryNamespaceName,
                    QueryUserId
                );
                Domain->ParentKey = RegisteredParentKey;
                const auto Task = Domain->Model();
                Task->StartBackgroundTask();
            }
        );
    }

    void FAccountDomain::Unsubscribe(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->Unsubscribe(
            Gs2::Account::Model::FAccount::TypeName,
            ParentKey,
            Gs2::Account::Domain::Model::FAccountDomain::CreateCacheKey(
                UserId
            ),
            CallbackID
        );
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif

