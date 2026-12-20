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

#include "GlobalCounter/Domain/Model/CounterModelMaster.h"
#include "GlobalCounter/Domain/Model/Namespace.h"
#include "GlobalCounter/Domain/Model/Counter.h"
#include "GlobalCounter/Domain/Model/Contribution.h"
#include "GlobalCounter/Domain/Model/ContributionAccessToken.h"
#include "GlobalCounter/Domain/Model/ReceivedReward.h"
#include "GlobalCounter/Domain/Model/ReceivedRewardAccessToken.h"
#include "GlobalCounter/Domain/Model/CounterModelMaster.h"
#include "GlobalCounter/Domain/Model/CurrentCounterMaster.h"
#include "GlobalCounter/Domain/Model/CounterModel.h"
#include "GlobalCounter/Domain/Model/User.h"
#include "GlobalCounter/Domain/Model/UserAccessToken.h"
#include "GlobalCounter/Model/Cache/CounterModelMaster.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionDomain.h"

namespace Gs2::GlobalCounter::Domain::Model
{

    FCounterModelMasterDomain::FCounterModelMasterDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const TOptional<FString> CounterName
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::GlobalCounter::FGs2GlobalCounterRestClient>(Gs2->RestSession)),
        NamespaceName(NamespaceName),
        CounterName(CounterName),
        ParentKey(Gs2::GlobalCounter::Domain::Model::FNamespaceDomain::CreateCacheParentKey(
            NamespaceName,
            "CounterModelMaster"
        ))
    {
    }

    FCounterModelMasterDomain::FCounterModelMasterDomain(
        const FCounterModelMasterDomain& From
    ):
        Gs2(From.Gs2),
        Service(From.Service),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        CounterName(From.CounterName),
        ParentKey(From.ParentKey)
    {

    }

    FCounterModelMasterDomain::FGetTask::FGetTask(
        const TSharedPtr<FCounterModelMasterDomain>& Self,
        const Request::FGetCounterModelMasterRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FCounterModelMasterDomain::FGetTask::FGetTask(
        const FGetTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FCounterModelMasterDomain::FGetTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FCounterModelMaster>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithCounterName(Self->CounterName);
        const auto Future = Self->Client->GetCounterModelMaster(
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


        Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            Request->GetCounterName(),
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

    TSharedPtr<FAsyncTask<FCounterModelMasterDomain::FGetTask>> FCounterModelMasterDomain::Get(
        Request::FGetCounterModelMasterRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FGetTask>>(this->AsShared(), Request);
    }

    FCounterModelMasterDomain::FUpdateTask::FUpdateTask(
        const TSharedPtr<FCounterModelMasterDomain>& Self,
        const Request::FUpdateCounterModelMasterRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FCounterModelMasterDomain::FUpdateTask::FUpdateTask(
        const FUpdateTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FCounterModelMasterDomain::FUpdateTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FCounterModelMasterDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithCounterName(Self->CounterName);
        const auto Future = Self->Client->UpdateCounterModelMaster(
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


        Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            Request->GetCounterName(),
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

    TSharedPtr<FAsyncTask<FCounterModelMasterDomain::FUpdateTask>> FCounterModelMasterDomain::Update(
        Request::FUpdateCounterModelMasterRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FUpdateTask>>(this->AsShared(), Request);
    }

    FCounterModelMasterDomain::FDeleteTask::FDeleteTask(
        const TSharedPtr<FCounterModelMasterDomain>& Self,
        const Request::FDeleteCounterModelMasterRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FCounterModelMasterDomain::FDeleteTask::FDeleteTask(
        const FDeleteTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FCounterModelMasterDomain::FDeleteTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FCounterModelMasterDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithCounterName(Self->CounterName);
        const auto Future = Self->Client->DeleteCounterModelMaster(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            const auto Error = Future->GetTask().Error();
            if (Error.IsValid() && Error->IsChildOf(Gs2::Core::Model::FNotFoundError::Class))
            {
                *Result = Self;
                return nullptr;
            }
            return Error;
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();


              Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::Delete(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            Request->GetCounterName(),
            TOptional<int32>()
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

    TSharedPtr<FAsyncTask<FCounterModelMasterDomain::FDeleteTask>> FCounterModelMasterDomain::Delete(
        Request::FDeleteCounterModelMasterRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteTask>>(this->AsShared(), Request);
    }

    FString FCounterModelMasterDomain::CreateCacheParentKey(
        TOptional<FString> NamespaceName,
        TOptional<FString> CounterName,
        FString ChildType
    )
    {
        return FString("") +
            (NamespaceName.IsSet() ? *NamespaceName : "null") + ":" +
            (CounterName.IsSet() ? *CounterName : "null") + ":" +
            ChildType;
    }

    FString FCounterModelMasterDomain::CreateCacheKey(
        TOptional<FString> CounterName
    )
    {
        return FString("") +
            (CounterName.IsSet() ? *CounterName : "null");
    }

    FCounterModelMasterDomain::FModelTask::FModelTask(
        const TSharedPtr<FCounterModelMasterDomain> Self
    ): Self(Self)
    {

    }

    FCounterModelMasterDomain::FModelTask::FModelTask(
        const FModelTask& From
    ): TGs2Future(From), Self(From.Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FCounterModelMasterDomain::FModelTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FCounterModelMaster>> Result
    )
    {
        const auto CacheParentKey = Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::CreateCacheParentKey(

            Self->NamespaceName,
            TOptional<int32>()
        );
        const auto CacheKey = Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::CreateCacheKey(

            Self->CounterName
        );
        return Self->Gs2->Cache->ExecuteWithKeyLock(
            Gs2::GlobalCounter::Model::FCounterModelMaster::TypeName,
            CacheParentKey,
            CacheKey,
            [Self = Self, Result]() -> Gs2::Core::Model::FGs2ErrorPtr
            {
                Gs2::GlobalCounter::Model::FCounterModelMasterPtr Value;
                const auto CacheHit = Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::TryGet(
                    Self->Gs2->Cache,

                    Self->NamespaceName,
                    Self->CounterName,
                    TOptional<int32>(),
                    &Value
                );
                if (CacheHit)
                {
                    *Result = Value;
                    return nullptr;
                }
                const auto Error = Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::Fetch(
                    Self->Gs2->Cache,

                    Self->NamespaceName,
                    Self->CounterName,
                    TOptional<int32>(),
                    [Self](Gs2::GlobalCounter::Model::FCounterModelMasterPtr* OutItem) -> Gs2::Core::Model::FGs2ErrorPtr
                    {
                        const auto Future = Self->Get(
                            MakeShared<Gs2::GlobalCounter::Request::FGetCounterModelMasterRequest>()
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

    TSharedPtr<FAsyncTask<FCounterModelMasterDomain::FModelTask>> FCounterModelMasterDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FCounterModelMasterDomain::FModelTask>>(this->AsShared());
    }

    void FCounterModelMasterDomain::Invalidate()
    {
        Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::Delete(
            Gs2->Cache,

            NamespaceName,
            CounterName,
            TOptional<int32>()
        );
    }

    FCounterModelMasterDomain::FSubscribeWithInitialCallTask::FSubscribeWithInitialCallTask(
        const TSharedPtr<FCounterModelMasterDomain>& Self,
        TFunction<void(Gs2::GlobalCounter::Model::FCounterModelMasterPtr)> Callback
    ):
        Self(Self),
        Callback(Callback)
    {
    }

    FCounterModelMasterDomain::FSubscribeWithInitialCallTask::FSubscribeWithInitialCallTask(
        const FSubscribeWithInitialCallTask& From
    ):
        TGs2Future(From),
        Self(From.Self),
        Callback(From.Callback)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FCounterModelMasterDomain::FSubscribeWithInitialCallTask::Action(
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

    TSharedPtr<FAsyncTask<FCounterModelMasterDomain::FSubscribeWithInitialCallTask>> FCounterModelMasterDomain::SubscribeWithInitialCall(
        TFunction<void(Gs2::GlobalCounter::Model::FCounterModelMasterPtr)> Callback
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeWithInitialCallTask>>(this->AsShared(), Callback);
    }

    Gs2::Core::Domain::CallbackID FCounterModelMasterDomain::Subscribe(
        TFunction<void(Gs2::GlobalCounter::Model::FCounterModelMasterPtr)> Callback
    )
    {
        const auto SubscriptionParentKey = Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::CreateCacheParentKey(

            NamespaceName,
            TOptional<int32>()
        );
        const auto SubscriptionCacheKey = Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::CreateCacheKey(

            CounterName
        );
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = Gs2;
        const TWeakPtr<GlobalCounter::Domain::FGs2GlobalCounterDomain> WeakService = Service;
        const FString RegisteredParentKey = SubscriptionParentKey;
        const TOptional<FString> QueryNamespaceName = NamespaceName;
        const TOptional<FString> QueryCounterName = CounterName;
        return Gs2->Cache->Subscribe(
            Gs2::GlobalCounter::Model::FCounterModelMaster::TypeName,
            SubscriptionParentKey,
            SubscriptionCacheKey,
            [Callback](TSharedPtr<FGs2Object> obj)
            {
                Callback(StaticCastSharedPtr<Gs2::GlobalCounter::Model::FCounterModelMaster>(obj));
            },
            [WeakGs2, WeakService, RegisteredParentKey, QueryNamespaceName, QueryCounterName]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid())
                {
                    return;
                }
                const auto Domain = MakeShared<FCounterModelMasterDomain>(
                    Owner,
                    WeakService.Pin(),
                    QueryNamespaceName,
                    QueryCounterName
                );
                Domain->ParentKey = RegisteredParentKey;
                const auto Task = Domain->Model();
                Task->StartBackgroundTask();
            }
        );
    }

    void FCounterModelMasterDomain::Unsubscribe(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        const auto SubscriptionParentKey = Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::CreateCacheParentKey(

            NamespaceName,
            TOptional<int32>()
        );
        const auto SubscriptionCacheKey = Gs2::GlobalCounter::Model::Cache::FCounterModelMasterCache::CreateCacheKey(

            CounterName
        );
        Gs2->Cache->Unsubscribe(
            Gs2::GlobalCounter::Model::FCounterModelMaster::TypeName,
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
