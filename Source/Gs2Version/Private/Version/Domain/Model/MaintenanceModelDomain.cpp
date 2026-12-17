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

#if defined(_MSC_VER)
#pragma warning (push)
#pragma warning (disable: 4458) // Declaration hides class member
#elif defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wshadow" // declaration shadows a field of
#endif

#include "Version/Domain/Model/MaintenanceModel.h"
#include "Version/Domain/Model/Namespace.h"
#include "Version/Domain/Model/VersionModelMaster.h"
#include "Version/Domain/Model/VersionModel.h"
#include "Version/Domain/Model/MaintenanceModelMaster.h"
#include "Version/Domain/Model/MaintenanceModel.h"
#include "Version/Domain/Model/AcceptVersion.h"
#include "Version/Domain/Model/AcceptVersionAccessToken.h"
#include "Version/Domain/Model/Checker.h"
#include "Version/Domain/Model/CheckerAccessToken.h"
#include "Version/Domain/Model/User.h"
#include "Version/Domain/Model/UserAccessToken.h"
#include "Version/Domain/Model/CurrentVersionMaster.h"
#include "Version/Model/Cache/MaintenanceModel.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionDomain.h"

namespace Gs2::Version::Domain::Model
{

    FMaintenanceModelDomain::FMaintenanceModelDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const Version::Domain::FGs2VersionDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const TOptional<FString> MaintenanceName
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::Version::FGs2VersionRestClient>(Gs2->RestSession)),
        NamespaceName(NamespaceName),
        MaintenanceName(MaintenanceName),
        ParentKey(Gs2::Version::Domain::Model::FNamespaceDomain::CreateCacheParentKey(
            NamespaceName,
            "MaintenanceModel"
        ))
    {
    }

    FMaintenanceModelDomain::FMaintenanceModelDomain(
        const FMaintenanceModelDomain& From
    ):
        Gs2(From.Gs2),
        Service(From.Service),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        MaintenanceName(From.MaintenanceName),
        ParentKey(From.ParentKey)
    {

    }

    FMaintenanceModelDomain::FGetTask::FGetTask(
        const TSharedPtr<FMaintenanceModelDomain>& Self,
        const Request::FGetMaintenanceModelRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FMaintenanceModelDomain::FGetTask::FGetTask(
        const FGetTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FMaintenanceModelDomain::FGetTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Version::Model::FMaintenanceModel>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithMaintenanceName(Self->MaintenanceName);
        const auto Future = Self->Client->GetMaintenanceModel(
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


        Gs2::Version::Model::Cache::FMaintenanceModelCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            Request->GetMaintenanceName(),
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
        *Result = ResultModel->GetItem();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FMaintenanceModelDomain::FGetTask>> FMaintenanceModelDomain::Get(
        Request::FGetMaintenanceModelRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FGetTask>>(this->AsShared(), Request);
    }

    FString FMaintenanceModelDomain::CreateCacheParentKey(
        TOptional<FString> NamespaceName,
        TOptional<FString> MaintenanceName,
        FString ChildType
    )
    {
        return FString("") +
            (NamespaceName.IsSet() ? *NamespaceName : "null") + ":" +
            (MaintenanceName.IsSet() ? *MaintenanceName : "null") + ":" +
            ChildType;
    }

    FString FMaintenanceModelDomain::CreateCacheKey(
        TOptional<FString> MaintenanceName
    )
    {
        return FString("") +
            (MaintenanceName.IsSet() ? *MaintenanceName : "null");
    }

    FMaintenanceModelDomain::FModelTask::FModelTask(
        const TSharedPtr<FMaintenanceModelDomain> Self
    ): Self(Self)
    {

    }

    FMaintenanceModelDomain::FModelTask::FModelTask(
        const FModelTask& From
    ): TGs2Future(From), Self(From.Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FMaintenanceModelDomain::FModelTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Version::Model::FMaintenanceModel>> Result
    )
    {
        const auto CacheParentKey = Gs2::Version::Model::Cache::FMaintenanceModelCache::CreateCacheParentKey(

            Self->NamespaceName,
            TOptional<int32>()
        );
        const auto CacheKey = Gs2::Version::Model::Cache::FMaintenanceModelCache::CreateCacheKey(

            Self->MaintenanceName
        );
        return Self->Gs2->Cache->ExecuteWithKeyLock(
            Gs2::Version::Model::FMaintenanceModel::TypeName,
            CacheParentKey,
            CacheKey,
            [Self = Self, Result]() -> Gs2::Core::Model::FGs2ErrorPtr
            {
                Gs2::Version::Model::FMaintenanceModelPtr Value;
                const auto CacheHit = Gs2::Version::Model::Cache::FMaintenanceModelCache::TryGet(
                    Self->Gs2->Cache,

                    Self->NamespaceName,
                    Self->MaintenanceName,
                    TOptional<int32>(),
                    &Value
                );
                if (CacheHit)
                {
                    *Result = Value;
                    return nullptr;
                }
                const auto Error = Gs2::Version::Model::Cache::FMaintenanceModelCache::Fetch(
                    Self->Gs2->Cache,

                    Self->NamespaceName,
                    Self->MaintenanceName,
                    TOptional<int32>(),
                    [Self](Gs2::Version::Model::FMaintenanceModelPtr* OutItem) -> Gs2::Core::Model::FGs2ErrorPtr
                    {
                        const auto Future = Self->Get(
                            MakeShared<Gs2::Version::Request::FGetMaintenanceModelRequest>()
                        );
                        Future->StartSynchronousTask();
                        if (Future->GetTask().IsError()) return Future->GetTask().Error();
                        *OutItem = Future->GetTask().Result();
                        Future->EnsureCompletion();
                        return nullptr;
                    },
                    &Value
                );
                if (Error.IsValid()) return Error;
                *Result = Value;
                return nullptr;
            }
        );
    }

    TSharedPtr<FAsyncTask<FMaintenanceModelDomain::FModelTask>> FMaintenanceModelDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FMaintenanceModelDomain::FModelTask>>(this->AsShared());
    }

    void FMaintenanceModelDomain::Invalidate()
    {
        Gs2::Version::Model::Cache::FMaintenanceModelCache::Delete(
            Gs2->Cache,

            NamespaceName,
            MaintenanceName,
            TOptional<int32>()
        );
    }

    FMaintenanceModelDomain::FSubscribeWithInitialCallTask::FSubscribeWithInitialCallTask(
        const TSharedPtr<FMaintenanceModelDomain>& Self,
        TFunction<void(Gs2::Version::Model::FMaintenanceModelPtr)> Callback
    ):
        Self(Self),
        Callback(Callback)
    {
    }

    FMaintenanceModelDomain::FSubscribeWithInitialCallTask::FSubscribeWithInitialCallTask(
        const FSubscribeWithInitialCallTask& From
    ):
        TGs2Future(From),
        Self(From.Self),
        Callback(From.Callback)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FMaintenanceModelDomain::FSubscribeWithInitialCallTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
    )
    {
        const auto Task = Self->Model();
        Task->StartSynchronousTask();
        Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Item = Task->GetTask().Result();
        const auto CallbackId = Self->Subscribe(Callback);
        Callback(Item);
        *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FMaintenanceModelDomain::FSubscribeWithInitialCallTask>> FMaintenanceModelDomain::SubscribeWithInitialCall(
        TFunction<void(Gs2::Version::Model::FMaintenanceModelPtr)> Callback
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeWithInitialCallTask>>(this->AsShared(), Callback);
    }

    Gs2::Core::Domain::CallbackID FMaintenanceModelDomain::Subscribe(
        TFunction<void(Gs2::Version::Model::FMaintenanceModelPtr)> Callback
    )
    {
        const auto SubscriptionParentKey = Gs2::Version::Model::Cache::FMaintenanceModelCache::CreateCacheParentKey(

            NamespaceName,
            TOptional<int32>()
        );
        const auto SubscriptionCacheKey = Gs2::Version::Model::Cache::FMaintenanceModelCache::CreateCacheKey(

            MaintenanceName
        );
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = Gs2;
        const TWeakPtr<Version::Domain::FGs2VersionDomain> WeakService = Service;
        const FString RegisteredParentKey = SubscriptionParentKey;
        const TOptional<FString> QueryNamespaceName = NamespaceName;
        const TOptional<FString> QueryMaintenanceName = MaintenanceName;
        return Gs2->Cache->Subscribe(
            Gs2::Version::Model::FMaintenanceModel::TypeName,
            SubscriptionParentKey,
            SubscriptionCacheKey,
            [Callback](TSharedPtr<FGs2Object> obj)
            {
                Callback(StaticCastSharedPtr<Gs2::Version::Model::FMaintenanceModel>(obj));
            },
            [WeakGs2, WeakService, RegisteredParentKey, QueryNamespaceName, QueryMaintenanceName]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid())
                {
                    return;
                }
                const auto Domain = MakeShared<FMaintenanceModelDomain>(
                    Owner,
                    WeakService.Pin(),
                    QueryNamespaceName,
                    QueryMaintenanceName
                );
                Domain->ParentKey = RegisteredParentKey;
                const auto Task = Domain->Model();
                Task->StartBackgroundTask();
            }
        );
    }

    void FMaintenanceModelDomain::Unsubscribe(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        const auto SubscriptionParentKey = Gs2::Version::Model::Cache::FMaintenanceModelCache::CreateCacheParentKey(

            NamespaceName,
            TOptional<int32>()
        );
        const auto SubscriptionCacheKey = Gs2::Version::Model::Cache::FMaintenanceModelCache::CreateCacheKey(

            MaintenanceName
        );
        Gs2->Cache->Unsubscribe(
            Gs2::Version::Model::FMaintenanceModel::TypeName,
            SubscriptionParentKey,
            SubscriptionCacheKey,
            CallbackID
        );
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif
