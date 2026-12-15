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

#include "Guild/Domain/Model/Guild.h"
#include "Guild/Domain/Model/Namespace.h"
#include "Guild/Domain/Model/GuildModelMaster.h"
#include "Guild/Domain/Model/GuildModel.h"
#include "Guild/Domain/Model/User.h"
#include "Guild/Domain/Model/UserAccessToken.h"
#include "Guild/Domain/Model/Guild.h"
#include "Guild/Domain/Model/JoinedGuild.h"
#include "Guild/Domain/Model/JoinedGuildAccessToken.h"
#include "Guild/Domain/Model/LastGuildMasterActivity.h"
#include "Guild/Domain/Model/CurrentGuildMaster.h"
#include "Guild/Domain/Model/ReceiveMemberRequest.h"
#include "Guild/Domain/Model/SendMemberRequest.h"
#include "Guild/Domain/Model/SendMemberRequestAccessToken.h"
#include "Guild/Domain/Model/IgnoreUser.h"

#include "Guild/Model/Cache/IgnoreUser.h"
#include "Guild/Model/Cache/Guild.h"
#include "Guild/Model/Cache/ReceiveMemberRequest.h"
#include "Guild/Model/Cache/JoinedGuild.h"
#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionDomain.h"

namespace Gs2::Guild::Domain::Model
{

    FGuildDomain::FGuildDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const Guild::Domain::FGs2GuildDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const TOptional<FString> GuildModelName,
        const TOptional<FString> GuildName
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::Guild::FGs2GuildRestClient>(Gs2->RestSession)),
        NamespaceName(NamespaceName),
        GuildModelName(GuildModelName),
        GuildName(GuildName),
        ParentKey(Gs2::Guild::Model::Cache::FGuildCache::CreateCacheParentKey(
            NamespaceName,
            TOptional<int32>()
        ))
    {
    }

    FGuildDomain::FGuildDomain(
        const FGuildDomain& From
    ):
        Gs2(From.Gs2),
        Service(From.Service),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        GuildModelName(From.GuildModelName),
        GuildName(From.GuildName),
        ParentKey(From.ParentKey)
    {

    }

    FGuildDomain::FGetTask::FGetTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FGetGuildRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FGetTask::FGetTask(
        const FGetTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FGetTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Model::FGuild>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildModelName(Self->GuildModelName)
            ->WithGuildName(Self->GuildName);
        const auto Future = Self->Client->GetGuild(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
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

    TSharedPtr<FAsyncTask<FGuildDomain::FGetTask>> FGuildDomain::Get(
        Request::FGetGuildRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FGetTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FUpdateTask::FUpdateTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FUpdateGuildByGuildNameRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FUpdateTask::FUpdateTask(
        const FUpdateTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FUpdateTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildName(Self->GuildName)
            ->WithGuildModelName(Self->GuildModelName);
        const auto Future = Self->Client->UpdateGuildByGuildName(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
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

    TSharedPtr<FAsyncTask<FGuildDomain::FUpdateTask>> FGuildDomain::Update(
        Request::FUpdateGuildByGuildNameRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FUpdateTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FDeleteMemberTask::FDeleteMemberTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FDeleteMemberByGuildNameRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FDeleteMemberTask::FDeleteMemberTask(
        const FDeleteMemberTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FDeleteMemberTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildModelName(Self->GuildModelName)
            ->WithGuildName(Self->GuildName);
        const auto Future = Self->Client->DeleteMemberByGuildName(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Gs2::Guild::Model::Cache::FJoinedGuildCache::Delete(
            Self->Gs2->Cache,
            Self->NamespaceName,
            Request->GetTargetUserId(),
            Self->GuildModelName,
            Self->GuildName,
            TOptional<int32>()
        );
        Self->Gs2->Cache->ClearListCache(
            Gs2::Guild::Model::FJoinedGuild::TypeName,
            Gs2::Guild::Model::Cache::FJoinedGuildCache::CreateCacheParentKey(
                Self->NamespaceName,
                Request->GetTargetUserId(),
                TOptional<int32>()
            )
        );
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

    TSharedPtr<FAsyncTask<FGuildDomain::FDeleteMemberTask>> FGuildDomain::DeleteMember(
        Request::FDeleteMemberByGuildNameRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteMemberTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FUpdateMemberRoleTask::FUpdateMemberRoleTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FUpdateMemberRoleByGuildNameRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FUpdateMemberRoleTask::FUpdateMemberRoleTask(
        const FUpdateMemberRoleTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FUpdateMemberRoleTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildModelName(Self->GuildModelName)
            ->WithGuildName(Self->GuildName);
        const auto Future = Self->Client->UpdateMemberRoleByGuildName(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        if (ResultModel != nullptr) {
            
            if (ResultModel->GetItem() != nullptr)
            {
                Gs2::Guild::Model::Cache::FGuildCache::Put(
                    Self->Gs2->Cache,
                    Self->NamespaceName,
                    ResultModel->GetItem()->GetGuildModelName(),
                    Request->GetGuildName(),
                    TOptional<int32>(),
                    ResultModel->GetItem()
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

    TSharedPtr<FAsyncTask<FGuildDomain::FUpdateMemberRoleTask>> FGuildDomain::UpdateMemberRole(
        Request::FUpdateMemberRoleByGuildNameRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FUpdateMemberRoleTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FBatchUpdateMemberRoleTask::FBatchUpdateMemberRoleTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FBatchUpdateMemberRoleByGuildNameRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FBatchUpdateMemberRoleTask::FBatchUpdateMemberRoleTask(
        const FBatchUpdateMemberRoleTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FBatchUpdateMemberRoleTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildModelName(Self->GuildModelName)
            ->WithGuildName(Self->GuildName);
        const auto Future = Self->Client->BatchUpdateMemberRoleByGuildName(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        if (ResultModel != nullptr && ResultModel->GetItem() != nullptr)
        {
            Gs2::Guild::Model::Cache::FGuildCache::Put(
                Self->Gs2->Cache,
                Self->NamespaceName,
                ResultModel->GetItem()->GetGuildModelName(),
                Request->GetGuildName(),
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

    TSharedPtr<FAsyncTask<FGuildDomain::FBatchUpdateMemberRoleTask>> FGuildDomain::BatchUpdateMemberRole(
        Request::FBatchUpdateMemberRoleByGuildNameRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FBatchUpdateMemberRoleTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FDeleteTask::FDeleteTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FDeleteGuildByGuildNameRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FDeleteTask::FDeleteTask(
        const FDeleteTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FDeleteTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildModelName(Self->GuildModelName)
            ->WithGuildName(Self->GuildName);
        const auto Future = Self->Client->DeleteGuildByGuildName(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        if (ResultModel.IsValid() && ResultModel->GetItem().IsValid() && ResultModel->GetItem()->GetMembers().IsValid())
        {
            for (const auto& Member : *ResultModel->GetItem()->GetMembers())
            {
                if (!Member.IsValid() || !Member->GetUserId().IsSet())
                {
                    continue;
                }
                Gs2::Guild::Model::Cache::FJoinedGuildCache::Delete(
                    Self->Gs2->Cache,
                    Self->NamespaceName,
                    Member->GetUserId(),
                    ResultModel->GetItem()->GetGuildModelName(),
                    ResultModel->GetItem()->GetName(),
                    TOptional<int32>()
                );
                Self->Gs2->Cache->ClearListCache(
                    Gs2::Guild::Model::FJoinedGuild::TypeName,
                    Gs2::Guild::Model::Cache::FJoinedGuildCache::CreateCacheParentKey(
                        Self->NamespaceName,
                        Member->GetUserId(),
                        TOptional<int32>()
                    )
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

    TSharedPtr<FAsyncTask<FGuildDomain::FDeleteTask>> FGuildDomain::Delete(
        Request::FDeleteGuildByGuildNameRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FIncreaseMaximumCurrentMaximumMemberCountTask::FIncreaseMaximumCurrentMaximumMemberCountTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FIncreaseMaximumCurrentMaximumMemberCountByGuildNameRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FIncreaseMaximumCurrentMaximumMemberCountTask::FIncreaseMaximumCurrentMaximumMemberCountTask(
        const FIncreaseMaximumCurrentMaximumMemberCountTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FIncreaseMaximumCurrentMaximumMemberCountTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildModelName(Self->GuildModelName)
            ->WithGuildName(Self->GuildName);
        const auto Future = Self->Client->IncreaseMaximumCurrentMaximumMemberCountByGuildName(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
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

    TSharedPtr<FAsyncTask<FGuildDomain::FIncreaseMaximumCurrentMaximumMemberCountTask>> FGuildDomain::IncreaseMaximumCurrentMaximumMemberCount(
        Request::FIncreaseMaximumCurrentMaximumMemberCountByGuildNameRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FIncreaseMaximumCurrentMaximumMemberCountTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FDecreaseMaximumCurrentMaximumMemberCountTask::FDecreaseMaximumCurrentMaximumMemberCountTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FDecreaseMaximumCurrentMaximumMemberCountByGuildNameRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FDecreaseMaximumCurrentMaximumMemberCountTask::FDecreaseMaximumCurrentMaximumMemberCountTask(
        const FDecreaseMaximumCurrentMaximumMemberCountTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FDecreaseMaximumCurrentMaximumMemberCountTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildModelName(Self->GuildModelName)
            ->WithGuildName(Self->GuildName);
        const auto Future = Self->Client->DecreaseMaximumCurrentMaximumMemberCountByGuildName(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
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

    TSharedPtr<FAsyncTask<FGuildDomain::FDecreaseMaximumCurrentMaximumMemberCountTask>> FGuildDomain::DecreaseMaximumCurrentMaximumMemberCount(
        Request::FDecreaseMaximumCurrentMaximumMemberCountByGuildNameRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDecreaseMaximumCurrentMaximumMemberCountTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FVerifyCurrentMaximumMemberCountTask::FVerifyCurrentMaximumMemberCountTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FVerifyCurrentMaximumMemberCountByGuildNameRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FVerifyCurrentMaximumMemberCountTask::FVerifyCurrentMaximumMemberCountTask(
        const FVerifyCurrentMaximumMemberCountTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FVerifyCurrentMaximumMemberCountTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildModelName(Self->GuildModelName)
            ->WithGuildName(Self->GuildName);
        const auto Future = Self->Client->VerifyCurrentMaximumMemberCountByGuildName(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGuildDomain::FVerifyCurrentMaximumMemberCountTask>> FGuildDomain::VerifyCurrentMaximumMemberCount(
        Request::FVerifyCurrentMaximumMemberCountByGuildNameRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FVerifyCurrentMaximumMemberCountTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FVerifyIncludeMemberTask::FVerifyIncludeMemberTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FVerifyIncludeMemberByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FVerifyIncludeMemberTask::FVerifyIncludeMemberTask(
        const FVerifyIncludeMemberTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FVerifyIncludeMemberTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildModelName(Self->GuildModelName)
            ->WithGuildName(Self->GuildName);
        const auto Future = Self->Client->VerifyIncludeMemberByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGuildDomain::FVerifyIncludeMemberTask>> FGuildDomain::VerifyIncludeMember(
        Request::FVerifyIncludeMemberByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FVerifyIncludeMemberTask>>(this->AsShared(), Request);
    }

    FGuildDomain::FSetMaximumCurrentMaximumMemberCountTask::FSetMaximumCurrentMaximumMemberCountTask(
        const TSharedPtr<FGuildDomain>& Self,
        const Request::FSetMaximumCurrentMaximumMemberCountByGuildNameRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGuildDomain::FSetMaximumCurrentMaximumMemberCountTask::FSetMaximumCurrentMaximumMemberCountTask(
        const FSetMaximumCurrentMaximumMemberCountTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FSetMaximumCurrentMaximumMemberCountTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Domain::Model::FGuildDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithGuildName(Self->GuildName)
            ->WithGuildModelName(Self->GuildModelName);
        const auto Future = Self->Client->SetMaximumCurrentMaximumMemberCountByGuildName(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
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

    TSharedPtr<FAsyncTask<FGuildDomain::FSetMaximumCurrentMaximumMemberCountTask>> FGuildDomain::SetMaximumCurrentMaximumMemberCount(
        Request::FSetMaximumCurrentMaximumMemberCountByGuildNameRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FSetMaximumCurrentMaximumMemberCountTask>>(this->AsShared(), Request);
    }

    Gs2::Guild::Domain::Iterator::FDescribeReceiveRequestsByGuildNameIteratorPtr FGuildDomain::ReceiveRequestsByGuildName(
    ) const
    {
        return MakeShared<Gs2::Guild::Domain::Iterator::FDescribeReceiveRequestsByGuildNameIterator>(
            Gs2,
            Client,
            NamespaceName,
            GuildModelName,
            GuildName
        );
    }

    Gs2::Core::Domain::CallbackID FGuildDomain::SubscribeReceiveRequestsByGuildName(
    TFunction<void()> Callback
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::Guild::Model::FReceiveMemberRequest::TypeName,
            Gs2::Guild::Model::Cache::FReceiveMemberRequestCache::CreateCacheParentKey(
                NamespaceName,
                GuildModelName,
                GuildName,
                TOptional<int32>()
            ),
            Callback,
            Callback
        );
    }
    void FGuildDomain::UnsubscribeReceiveRequestsByGuildName(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::Guild::Model::FReceiveMemberRequest::TypeName,
            Gs2::Guild::Model::Cache::FReceiveMemberRequestCache::CreateCacheParentKey(
                NamespaceName,
                GuildModelName,
                GuildName,
                TOptional<int32>()
            ),
            CallbackID
        );
    }
    class FGuildDomain::FCollectReceiveRequestsByGuildNameTask : public Gs2::Core::Util::TGs2Future<TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr>>, public TSharedFromThis<FCollectReceiveRequestsByGuildNameTask>
    {
        const TSharedPtr<FGuildDomain> Self;
        const TFunction<void(TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr>)> OnCollected;

    public:
        explicit FCollectReceiveRequestsByGuildNameTask(const TSharedPtr<FGuildDomain>& Self, TFunction<void(TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr>)> OnCollected) : Self(Self), OnCollected(OnCollected) {}
        FCollectReceiveRequestsByGuildNameTask(const FCollectReceiveRequestsByGuildNameTask& From) : TGs2Future(From), Self(From.Self), OnCollected(From.OnCollected) {}
        virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr>>> Result) override
        {
            TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr> Items;
            auto Iterator = Self->ReceiveRequestsByGuildName()->begin();
            while (Iterator.HasNext())
            {
                if (Iterator.IsError()) return Iterator.Error();
                if (Iterator.IsCurrentValid()) Items.Add(Iterator.Current());
                ++Iterator;
            }
            if (Iterator.IsError()) return Iterator.Error();
            *Result = MakeShared<TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr>>(Items);
            if (OnCollected) OnCollected(Items);
            return nullptr;
        }
    };

    Gs2::Core::Domain::CallbackID FGuildDomain::SubscribeReceiveRequestsByGuildName(
        TFunction<void(TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr>)> Callback
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = this->Gs2;
        const TWeakPtr<Guild::Domain::FGs2GuildDomain> WeakService = this->Service;
        const auto QueryNamespaceName = NamespaceName;
        const auto QueryGuildModelName = GuildModelName;
        const auto QueryGuildName = GuildName;
        const auto Parent = Gs2::Guild::Model::Cache::FReceiveMemberRequestCache::CreateCacheParentKey(
        NamespaceName,
        GuildModelName,
        GuildName,
        TOptional<int32>()
    );
        return Gs2->Cache->ListSubscribeTyped(
            Gs2::Guild::Model::FReceiveMemberRequest::TypeName,
            Parent,
            [Callback, WeakGs2](const TArray<FGs2ObjectPtr>& Values)
            {
                if (!WeakGs2.Pin().IsValid()) return;
                TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr> TypedValues;
                for (const auto& Value : Values) if (Value.IsValid()) TypedValues.Add(StaticCastSharedPtr<Gs2::Guild::Model::FReceiveMemberRequest>(Value));
                Callback(TypedValues);
            },
            [WeakGs2, WeakService, Callback, QueryNamespaceName, QueryGuildModelName, QueryGuildName]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid()) return;
                const auto Domain = MakeShared<FGuildDomain>(Owner, WeakService.Pin(), QueryNamespaceName, QueryGuildModelName, QueryGuildName);
                const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectReceiveRequestsByGuildNameTask>>(Domain, Callback);
                Task->StartBackgroundTask();
            }
        );
    }

    void FGuildDomain::InvalidateReceiveRequestsByGuildName()
    {
        Gs2->Cache->ClearListCache(
            Gs2::Guild::Model::FReceiveMemberRequest::TypeName,
            Gs2::Guild::Model::Cache::FReceiveMemberRequestCache::CreateCacheParentKey(
        NamespaceName,
        GuildModelName,
        GuildName,
        TOptional<int32>()
    )
        );
    }

    FGuildDomain::FSubscribeReceiveRequestsByGuildNameWithInitialCallTask::FSubscribeReceiveRequestsByGuildNameWithInitialCallTask(const TSharedPtr<FGuildDomain>& Self, TFunction<void(TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr>)> Callback) : Self(Self), Callback(Callback) {}
    FGuildDomain::FSubscribeReceiveRequestsByGuildNameWithInitialCallTask::FSubscribeReceiveRequestsByGuildNameWithInitialCallTask(const FSubscribeReceiveRequestsByGuildNameWithInitialCallTask& From) : TGs2Future(From), Self(From.Self), Callback(From.Callback) {}
    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FSubscribeReceiveRequestsByGuildNameWithInitialCallTask::Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result)
    {
        const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectReceiveRequestsByGuildNameTask>>(Self, TFunction<void(TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr>)>());
        Task->StartSynchronousTask(); Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Values = Task->GetTask().Result();
        const auto CallbackId = Self->SubscribeReceiveRequestsByGuildName(Callback);
        Callback(*Values); *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }
    TSharedPtr<FAsyncTask<FGuildDomain::FSubscribeReceiveRequestsByGuildNameWithInitialCallTask>> FGuildDomain::SubscribeReceiveRequestsByGuildNameWithInitialCall(TFunction<void(TArray<Gs2::Guild::Model::FReceiveMemberRequestPtr>)> Callback)
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeReceiveRequestsByGuildNameWithInitialCallTask>>(this->AsShared(), Callback);
    }

    TSharedPtr<Gs2::Guild::Domain::Model::FReceiveMemberRequestDomain> FGuildDomain::ReceiveMemberRequest(
        const FString FromUserId
    )
    {
        return MakeShared<Gs2::Guild::Domain::Model::FReceiveMemberRequestDomain>(
            Gs2,
            Service,
            NamespaceName,
            GuildModelName,
            GuildName,
            FromUserId == TEXT("") ? TOptional<FString>() : TOptional<FString>(FromUserId)
        );
    }

    Gs2::Guild::Domain::Iterator::FDescribeIgnoreUsersByGuildNameIteratorPtr FGuildDomain::IgnoreUsersByGuildName(
    ) const
    {
        return MakeShared<Gs2::Guild::Domain::Iterator::FDescribeIgnoreUsersByGuildNameIterator>(
            Gs2,
            Client,
            NamespaceName,
            GuildModelName,
            GuildName
        );
    }

    Gs2::Core::Domain::CallbackID FGuildDomain::SubscribeIgnoreUsersByGuildName(
    TFunction<void()> Callback
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::Guild::Model::FIgnoreUser::TypeName,
            Gs2::Guild::Model::Cache::FIgnoreUserCache::CreateCacheParentKey(
                NamespaceName,
                GuildModelName,
                GuildName,
                TOptional<int32>()
            ),
            Callback,
            Callback
        );
    }
    void FGuildDomain::UnsubscribeIgnoreUsersByGuildName(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::Guild::Model::FIgnoreUser::TypeName,
            Gs2::Guild::Model::Cache::FIgnoreUserCache::CreateCacheParentKey(
                NamespaceName,
                GuildModelName,
                GuildName,
                TOptional<int32>()
            ),
            CallbackID
        );
    }
    class FGuildDomain::FCollectIgnoreUsersByGuildNameTask : public Gs2::Core::Util::TGs2Future<TArray<Gs2::Guild::Model::FIgnoreUserPtr>>, public TSharedFromThis<FCollectIgnoreUsersByGuildNameTask>
    {
        const TSharedPtr<FGuildDomain> Self;
        const TFunction<void(TArray<Gs2::Guild::Model::FIgnoreUserPtr>)> OnCollected;

    public:
        explicit FCollectIgnoreUsersByGuildNameTask(const TSharedPtr<FGuildDomain>& Self, TFunction<void(TArray<Gs2::Guild::Model::FIgnoreUserPtr>)> OnCollected) : Self(Self), OnCollected(OnCollected) {}
        FCollectIgnoreUsersByGuildNameTask(const FCollectIgnoreUsersByGuildNameTask& From) : TGs2Future(From), Self(From.Self), OnCollected(From.OnCollected) {}
        virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<TArray<Gs2::Guild::Model::FIgnoreUserPtr>>> Result) override
        {
            TArray<Gs2::Guild::Model::FIgnoreUserPtr> Items;
            auto Iterator = Self->IgnoreUsersByGuildName()->begin();
            while (Iterator.HasNext())
            {
                if (Iterator.IsError()) return Iterator.Error();
                if (Iterator.IsCurrentValid()) Items.Add(Iterator.Current());
                ++Iterator;
            }
            if (Iterator.IsError()) return Iterator.Error();
            *Result = MakeShared<TArray<Gs2::Guild::Model::FIgnoreUserPtr>>(Items);
            if (OnCollected) OnCollected(Items);
            return nullptr;
        }
    };

    Gs2::Core::Domain::CallbackID FGuildDomain::SubscribeIgnoreUsersByGuildName(
        TFunction<void(TArray<Gs2::Guild::Model::FIgnoreUserPtr>)> Callback
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = this->Gs2;
        const TWeakPtr<Guild::Domain::FGs2GuildDomain> WeakService = this->Service;
        const auto QueryNamespaceName = NamespaceName;
        const auto QueryGuildModelName = GuildModelName;
        const auto QueryGuildName = GuildName;
        const auto Parent = Gs2::Guild::Model::Cache::FIgnoreUserCache::CreateCacheParentKey(
        NamespaceName,
        GuildModelName,
        GuildName,
        TOptional<int32>()
    );
        return Gs2->Cache->ListSubscribeTyped(
            Gs2::Guild::Model::FIgnoreUser::TypeName,
            Parent,
            [Callback, WeakGs2](const TArray<FGs2ObjectPtr>& Values)
            {
                if (!WeakGs2.Pin().IsValid()) return;
                TArray<Gs2::Guild::Model::FIgnoreUserPtr> TypedValues;
                for (const auto& Value : Values) if (Value.IsValid()) TypedValues.Add(StaticCastSharedPtr<Gs2::Guild::Model::FIgnoreUser>(Value));
                Callback(TypedValues);
            },
            [WeakGs2, WeakService, Callback, QueryNamespaceName, QueryGuildModelName, QueryGuildName]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid()) return;
                const auto Domain = MakeShared<FGuildDomain>(Owner, WeakService.Pin(), QueryNamespaceName, QueryGuildModelName, QueryGuildName);
                const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectIgnoreUsersByGuildNameTask>>(Domain, Callback);
                Task->StartBackgroundTask();
            }
        );
    }

    void FGuildDomain::InvalidateIgnoreUsersByGuildName()
    {
        Gs2->Cache->ClearListCache(
            Gs2::Guild::Model::FIgnoreUser::TypeName,
            Gs2::Guild::Model::Cache::FIgnoreUserCache::CreateCacheParentKey(
        NamespaceName,
        GuildModelName,
        GuildName,
        TOptional<int32>()
    )
        );
    }

    FGuildDomain::FSubscribeIgnoreUsersByGuildNameWithInitialCallTask::FSubscribeIgnoreUsersByGuildNameWithInitialCallTask(const TSharedPtr<FGuildDomain>& Self, TFunction<void(TArray<Gs2::Guild::Model::FIgnoreUserPtr>)> Callback) : Self(Self), Callback(Callback) {}
    FGuildDomain::FSubscribeIgnoreUsersByGuildNameWithInitialCallTask::FSubscribeIgnoreUsersByGuildNameWithInitialCallTask(const FSubscribeIgnoreUsersByGuildNameWithInitialCallTask& From) : TGs2Future(From), Self(From.Self), Callback(From.Callback) {}
    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FSubscribeIgnoreUsersByGuildNameWithInitialCallTask::Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result)
    {
        const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectIgnoreUsersByGuildNameTask>>(Self, TFunction<void(TArray<Gs2::Guild::Model::FIgnoreUserPtr>)>());
        Task->StartSynchronousTask(); Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Values = Task->GetTask().Result();
        const auto CallbackId = Self->SubscribeIgnoreUsersByGuildName(Callback);
        Callback(*Values); *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }
    TSharedPtr<FAsyncTask<FGuildDomain::FSubscribeIgnoreUsersByGuildNameWithInitialCallTask>> FGuildDomain::SubscribeIgnoreUsersByGuildNameWithInitialCall(TFunction<void(TArray<Gs2::Guild::Model::FIgnoreUserPtr>)> Callback)
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeIgnoreUsersByGuildNameWithInitialCallTask>>(this->AsShared(), Callback);
    }

    TSharedPtr<Gs2::Guild::Domain::Model::FIgnoreUserDomain> FGuildDomain::IgnoreUser(
    )
    {
        return MakeShared<Gs2::Guild::Domain::Model::FIgnoreUserDomain>(
            Gs2,
            Service,
            NamespaceName,
            GuildModelName,
            GuildName
        );
    }

    FString FGuildDomain::CreateCacheParentKey(
        TOptional<FString> NamespaceName,
        TOptional<FString> GuildModelName,
        TOptional<FString> GuildName,
        FString ChildType
    )
    {
        return FString("") +
            (NamespaceName.IsSet() ? *NamespaceName : "null") + ":" +
            (GuildModelName.IsSet() ? *GuildModelName : "null") + ":" +
            (GuildName.IsSet() ? *GuildName : "null") + ":" +
            ChildType;
    }

    FString FGuildDomain::CreateCacheKey(
        TOptional<FString> GuildModelName,
        TOptional<FString> GuildName
    )
    {
        return FString("") +
            (GuildModelName.IsSet() ? *GuildModelName : "null") + ":" + 
            (GuildName.IsSet() ? *GuildName : "null");
    }

    FGuildDomain::FModelTask::FModelTask(
        const TSharedPtr<FGuildDomain> Self,
        const Gs2::Auth::Model::FAccessTokenPtr accessToken
    ): Self(Self), accessToken(accessToken)
    {

    }

    FGuildDomain::FModelTask::FModelTask(
        const FModelTask& From
    ): TGs2Future(From), Self(From.Self), accessToken(From.accessToken)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FGuildDomain::FModelTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Guild::Model::FGuild>> Result
    )
    {
        const FString CacheKey = Gs2::Guild::Model::Cache::FGuildCache::CreateCacheKey(
            Self->GuildModelName,
            Self->GuildName
        );
        return Self->Gs2->Cache->ExecuteWithKeyLock(
            Gs2::Guild::Model::FGuild::TypeName,
            Self->ParentKey,
            CacheKey,
            [this, Result, CacheKey]() -> Gs2::Core::Model::FGs2ErrorPtr
            {
                // ReSharper disable once CppLocalVariableMayBeConst
                TSharedPtr<Gs2::Guild::Model::FGuild> Value;
                auto bCacheHit = Self->Gs2->Cache->TryGet<Gs2::Guild::Model::FGuild>(
                    Self->ParentKey,
                    CacheKey,
                    &Value
                );
                if (!bCacheHit) {
                    const auto Future = Self->Get(
                        MakeShared<Gs2::Guild::Request::FGetGuildRequest>()
                            ->WithAccessToken(*accessToken->GetToken())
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
                            Gs2::Guild::Model::FGuild::TypeName,
                            Self->ParentKey,
                            CacheKey,
                            nullptr,
                            FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
                        );

                        if (!Error->GetErrors().IsValid() || Error->Count() == 0 || !Error->Detail(0).IsValid() || Error->Detail(0)->GetComponent() != "guild")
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
                        Gs2::Guild::Model::FGuild::TypeName,
                        Self->ParentKey,
                        CacheKey,
                        &ExistingObject
                    );
                    if (!Existing || ExistingObject != Value)
                    {
                        Self->Gs2->Cache->Put(
                            Gs2::Guild::Model::FGuild::TypeName,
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

    TSharedPtr<FAsyncTask<FGuildDomain::FModelTask>> FGuildDomain::Model(
        Gs2::Auth::Model::FAccessTokenPtr accessToken
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FGuildDomain::FModelTask>>(
            this->AsShared(),
            accessToken
        );
    }

    Gs2::Core::Domain::CallbackID FGuildDomain::Subscribe(
        TFunction<void(Gs2::Guild::Model::FGuildPtr)> Callback
    )
    {
        return Gs2->Cache->Subscribe(
            Gs2::Guild::Model::FGuild::TypeName,
            ParentKey,
            Gs2::Guild::Model::Cache::FGuildCache::CreateCacheKey(
                GuildModelName,
                GuildName
            ),
            [Callback](TSharedPtr<FGs2Object> obj)
            {
                Callback(StaticCastSharedPtr<Gs2::Guild::Model::FGuild>(obj));
            }
        );
    }

    void FGuildDomain::Unsubscribe(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->Unsubscribe(
            Gs2::Guild::Model::FGuild::TypeName,
            ParentKey,
            Gs2::Guild::Model::Cache::FGuildCache::CreateCacheKey(
                GuildModelName,
                GuildName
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

