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

#include "GlobalCounter/Domain/Model/ReceivedRewardAccessToken.h"
#include "GlobalCounter/Domain/Model/ReceivedReward.h"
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
#include "GlobalCounter/Model/Cache/ReceivedReward.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionAccessTokenDomain.h"

namespace Gs2::GlobalCounter::Domain::Model
{

    FReceivedRewardAccessTokenDomain::FReceivedRewardAccessTokenDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const TOptional<FString> CounterName,
        const TOptional<FString> TargetId,
        const TOptional<int64> Season
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::GlobalCounter::FGs2GlobalCounterRestClient>(Gs2->RestSession)),
        NamespaceName(NamespaceName),
        AccessToken(AccessToken),
        CounterName(CounterName),
        TargetId(TargetId),
        Season(Season),
        ParentKey(Gs2::GlobalCounter::Domain::Model::FUserDomain::CreateCacheParentKey(
            NamespaceName,
            UserId(),
            "ReceivedReward"
        ))
    {
    }

    FReceivedRewardAccessTokenDomain::FReceivedRewardAccessTokenDomain(
        const FReceivedRewardAccessTokenDomain& From
    ):
        Gs2(From.Gs2),
        Service(From.Service),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        AccessToken(From.AccessToken),
        CounterName(From.CounterName),
        TargetId(From.TargetId),
        Season(From.Season),
        ParentKey(From.ParentKey)
    {

    }

    FReceivedRewardAccessTokenDomain::FGetTask::FGetTask(
        const TSharedPtr<FReceivedRewardAccessTokenDomain>& Self,
        const Request::FGetReceivedRewardRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FReceivedRewardAccessTokenDomain::FGetTask::FGetTask(
        const FGetTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FReceivedRewardAccessTokenDomain::FGetTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FReceivedReward>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithAccessToken(Self->AccessToken->GetToken())
            ->WithCounterName(Self->CounterName)
            ->WithTargetId(Self->TargetId)
            ->WithSeason(Self->Season);
        const auto CacheOwnerSnapshotUserId = Self->AccessToken.IsValid() ? Self->UserId() : TOptional<FString>();
        const auto CacheOwnerSnapshotTimeOffset = Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>();
        const auto Future = Self->Client->GetReceivedReward(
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
              }if (!((CacheOwnerSnapshotUserId)).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            (CacheOwnerSnapshotUserId),
            ResultModel->GetItem()->GetCounterName(),
            ResultModel->GetItem()->GetTargetId(),
            ResultModel->GetItem()->GetSeason().Get(int64{}),
            CacheOwnerSnapshotTimeOffset,
            ResultModel->GetItem()
        );
            }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        *Result = ResultModel->GetItem();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FReceivedRewardAccessTokenDomain::FGetTask>> FReceivedRewardAccessTokenDomain::Get(
        Request::FGetReceivedRewardRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FGetTask>>(this->AsShared(), Request);
    }

    FString FReceivedRewardAccessTokenDomain::CreateCacheParentKey(
        TOptional<FString> NamespaceName,
        TOptional<FString> UserId,
        TOptional<FString> CounterName,
        TOptional<FString> TargetId,
        TOptional<int64> Season,
        FString ChildType
    )
    {
        return FString("") +
            (NamespaceName.IsSet() ? *NamespaceName : "null") + ":" +
            (UserId.IsSet() ? *UserId : "null") + ":" +
            (CounterName.IsSet() ? *CounterName : "null") + ":" +
            (TargetId.IsSet() ? *TargetId : "null") + ":" +
            (Season.IsSet() ? FString::FromInt(*Season) : "null") + ":" +
            ChildType;
    }

    FString FReceivedRewardAccessTokenDomain::CreateCacheKey(
        TOptional<FString> CounterName,
        TOptional<FString> TargetId,
        TOptional<int64> Season
    )
    {
        return FString("") +
            (CounterName.IsSet() ? *CounterName : "null") + ":" +
            (TargetId.IsSet() ? *TargetId : "null") + ":" +
            (Season.IsSet() ? FString::FromInt(*Season) : "null");
    }

    FReceivedRewardAccessTokenDomain::FModelTask::FModelTask(
        const TSharedPtr<FReceivedRewardAccessTokenDomain> Self
    ): Self(Self)
    {

    }

    FReceivedRewardAccessTokenDomain::FModelTask::FModelTask(
        const FModelTask& From
    ): TGs2Future(From), Self(From.Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FReceivedRewardAccessTokenDomain::FModelTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FReceivedReward>> Result
    )
    {
        const auto CacheParentKey = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(

            Self->NamespaceName,
            Self->AccessToken.IsValid() ? Self->UserId() : TOptional<FString>(),
            Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>()
        );
        const auto CacheKey = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheKey(

            Self->CounterName,
            Self->TargetId,
            Self->Season
        );
        return Self->Gs2->Cache->ExecuteWithKeyLock(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            CacheParentKey,
            CacheKey,
            [Self = Self, Result]() -> Gs2::Core::Model::FGs2ErrorPtr
            {
                Gs2::GlobalCounter::Model::FReceivedRewardPtr Value;
                const auto CacheHit = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::TryGet(
                    Self->Gs2->Cache,

                    Self->NamespaceName,
                    Self->AccessToken.IsValid() ? Self->UserId() : TOptional<FString>(),
                    Self->CounterName,
                    Self->TargetId,
                    Self->Season,
                    Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>(),
                    &Value
                );
                if (CacheHit)
                {
                    *Result = Value;
                    return nullptr;
                }
                const auto Error = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::Fetch(
                    Self->Gs2->Cache,

                    Self->NamespaceName,
                    Self->AccessToken.IsValid() ? Self->UserId() : TOptional<FString>(),
                    Self->CounterName,
                    Self->TargetId,
                    Self->Season,
                    Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>(),
                    [Self](Gs2::GlobalCounter::Model::FReceivedRewardPtr* OutItem) -> Gs2::Core::Model::FGs2ErrorPtr
                    {
                        const auto Future = Self->Get(
                            MakeShared<Gs2::GlobalCounter::Request::FGetReceivedRewardRequest>()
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

    TSharedPtr<FAsyncTask<FReceivedRewardAccessTokenDomain::FModelTask>> FReceivedRewardAccessTokenDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FReceivedRewardAccessTokenDomain::FModelTask>>(this->AsShared());
    }

    void FReceivedRewardAccessTokenDomain::Invalidate()
    {
        Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::Delete(
            Gs2->Cache,

            NamespaceName,
            AccessToken.IsValid() ? UserId() : TOptional<FString>(),
            CounterName,
            TargetId,
            Season,
            AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
        );
    }

    FReceivedRewardAccessTokenDomain::FSubscribeWithInitialCallTask::FSubscribeWithInitialCallTask(
        const TSharedPtr<FReceivedRewardAccessTokenDomain>& Self,
        TFunction<void(Gs2::GlobalCounter::Model::FReceivedRewardPtr)> Callback
    ):
        Self(Self),
        Callback(Callback)
    {
    }

    FReceivedRewardAccessTokenDomain::FSubscribeWithInitialCallTask::FSubscribeWithInitialCallTask(
        const FSubscribeWithInitialCallTask& From
    ):
        TGs2Future(From),
        Self(From.Self),
        Callback(From.Callback)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FReceivedRewardAccessTokenDomain::FSubscribeWithInitialCallTask::Action(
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

    TSharedPtr<FAsyncTask<FReceivedRewardAccessTokenDomain::FSubscribeWithInitialCallTask>> FReceivedRewardAccessTokenDomain::SubscribeWithInitialCall(
        TFunction<void(Gs2::GlobalCounter::Model::FReceivedRewardPtr)> Callback
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeWithInitialCallTask>>(this->AsShared(), Callback);
    }

    Gs2::Core::Domain::CallbackID FReceivedRewardAccessTokenDomain::Subscribe(
        TFunction<void(Gs2::GlobalCounter::Model::FReceivedRewardPtr)> Callback
    )
    {
        const auto SubscriptionParentKey = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(

            NamespaceName,
            AccessToken.IsValid() ? UserId() : TOptional<FString>(),
            AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
        );
        const auto SubscriptionCacheKey = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheKey(

            CounterName,
            TargetId,
            Season
        );
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = Gs2;
        const TWeakPtr<GlobalCounter::Domain::FGs2GlobalCounterDomain> WeakService = Service;
        const FString RegisteredParentKey = SubscriptionParentKey;
        const TOptional<FString> QueryNamespaceName = NamespaceName;
        const TOptional<FString> QueryCounterName = CounterName;
        const TOptional<FString> QueryTargetId = TargetId;
        const TOptional<int64> QuerySeason = Season;
        const auto SourceToken = AccessToken;
        const TOptional<FString> RegisteredUserId = SourceToken.IsValid()
            ? TOptional<FString>(SourceToken->GetUserId())
            : TOptional<FString>();
        const int32 RegisteredTimeOffset = SourceToken.IsValid() ? SourceToken->GetTimeOffset().Get(0) : 0;
        return Gs2->Cache->Subscribe(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            SubscriptionParentKey,
            SubscriptionCacheKey,
            [Callback](TSharedPtr<FGs2Object> obj)
            {
                Callback(StaticCastSharedPtr<Gs2::GlobalCounter::Model::FReceivedReward>(obj));
            },
            [WeakGs2, WeakService, RegisteredParentKey, QueryNamespaceName, QueryCounterName, QueryTargetId, QuerySeason, SourceToken, RegisteredUserId, RegisteredTimeOffset]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid() || !SourceToken.IsValid() || !RegisteredUserId.IsSet())
                {
                    return;
                }
                const auto TokenSnapshot = MakeShared<Gs2::Auth::Model::FAccessToken>(*SourceToken);
                if (TokenSnapshot->GetUserId() != RegisteredUserId || TokenSnapshot->GetTimeOffset().Get(0) != RegisteredTimeOffset)
                {
                    return;
                }
                const auto Domain = MakeShared<FReceivedRewardAccessTokenDomain>(
                    Owner,
                    WeakService.Pin(),
                    QueryNamespaceName,
                    TokenSnapshot,
                    QueryCounterName,
                    QueryTargetId,
                    QuerySeason
                );
                Domain->ParentKey = RegisteredParentKey;
                const auto Task = Domain->Model();
                Task->StartBackgroundTask();
            }
        );
    }

    void FReceivedRewardAccessTokenDomain::Unsubscribe(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        const auto SubscriptionParentKey = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(

            NamespaceName,
            AccessToken.IsValid() ? UserId() : TOptional<FString>(),
            AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
        );
        const auto SubscriptionCacheKey = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheKey(

            CounterName,
            TargetId,
            Season
        );
        Gs2->Cache->Unsubscribe(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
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
