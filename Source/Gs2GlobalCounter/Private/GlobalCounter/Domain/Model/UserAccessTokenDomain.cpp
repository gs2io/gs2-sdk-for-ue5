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

#include "GlobalCounter/Domain/Model/UserAccessToken.h"
#include "GlobalCounter/Domain/Model/User.h"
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
#include "GlobalCounter/Domain/SpeculativeExecutor/Transaction/ReceiveRewardByUserIdSpeculativeExecutor.h"
#include "GlobalCounter/Model/Cache/Contribution.h"
#include "GlobalCounter/Model/Cache/ReceivedReward.h"
#include "GlobalCounter/Model/Cache/CounterModel.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionAccessTokenDomain.h"

namespace Gs2::GlobalCounter::Domain::Model
{

    FUserAccessTokenDomain::FUserAccessTokenDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::GlobalCounter::FGs2GlobalCounterRestClient>(Gs2->RestSession)),
        NamespaceName(NamespaceName),
        AccessToken(AccessToken),
        ParentKey(Gs2::GlobalCounter::Domain::Model::FNamespaceDomain::CreateCacheParentKey(
            NamespaceName,
            "User"
        ))
    {
    }

    FUserAccessTokenDomain::FUserAccessTokenDomain(
        const FUserAccessTokenDomain& From
    ):
        Gs2(From.Gs2),
        Service(From.Service),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        AccessToken(From.AccessToken),
        ParentKey(From.ParentKey)
    {

    }

    FUserAccessTokenDomain::FReceiveRewardTask::FReceiveRewardTask(
        const TSharedPtr<FUserAccessTokenDomain>& Self,
        const Request::FReceiveRewardRequestPtr Request,
        bool SpeculativeExecute
    ): Self(Self), Request(Request), SpeculativeExecute(SpeculativeExecute)
    {

    }

    FUserAccessTokenDomain::FReceiveRewardTask::FReceiveRewardTask(
        const FReceiveRewardTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request), SpeculativeExecute(From.SpeculativeExecute)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FUserAccessTokenDomain::FReceiveRewardTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Core::Domain::FTransactionAccessTokenDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithAccessToken(Self->AccessToken->GetToken());
        const auto CacheOwnerSnapshotTimeOffset = Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>();
        const auto Future = Self->Client->ReceiveReward(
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


        Gs2::GlobalCounter::Model::Cache::FCounterModelCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            Request->GetCounterName(),
            CacheOwnerSnapshotTimeOffset,
            ResultModel->GetItem()
        );
            }
        const auto Transaction = Gs2::Core::Domain::Internal::FTransactionDomainFactory::ToTransaction(
            Self->Gs2,
            Self->AccessToken,
            ResultModel->GetAutoRunStampSheet().IsSet() ? *ResultModel->GetAutoRunStampSheet() : false,
            ResultModel->GetTransactionId().IsSet() ? *ResultModel->GetTransactionId() : FString(),
            ResultModel->GetStampSheet().IsSet() ? *ResultModel->GetStampSheet() : FString(),
            ResultModel->GetStampSheetEncryptionKeyId().IsSet() ? *ResultModel->GetStampSheetEncryptionKeyId() : FString(),
            ResultModel->GetAtomicCommit().IsSet() ? *ResultModel->GetAtomicCommit() : false,
            ResultModel->GetTransactionResult()
        );
        const auto Future3 = Transaction->Wait(true);
        Future3->StartSynchronousTask();
        if (Future3->GetTask().IsError())
        {
            return Future3->GetTask().Error();
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        *Result = Transaction;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FUserAccessTokenDomain::FReceiveRewardTask>> FUserAccessTokenDomain::ReceiveReward(
        Request::FReceiveRewardRequestPtr Request,
        bool SpeculativeExecute
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FReceiveRewardTask>>(this->AsShared(), Request, SpeculativeExecute);
    }

    Gs2::GlobalCounter::Domain::Iterator::FDescribeContributionsIteratorPtr FUserAccessTokenDomain::Contributions(
        const TOptional<FString> CounterName
    ) const
    {
        return MakeShared<Gs2::GlobalCounter::Domain::Iterator::FDescribeContributionsIterator>(
            Gs2,
            Client,
            NamespaceName,
            AccessToken,
            CounterName
        );
    }

    Gs2::Core::Domain::CallbackID FUserAccessTokenDomain::SubscribeContributions(
    TFunction<void()> Callback, const TOptional<FString> CounterName
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::GlobalCounter::Model::FContribution::TypeName,
            Gs2::GlobalCounter::Model::Cache::FContributionCache::CreateCacheParentKey(
                NamespaceName,
                AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
                AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
            ),
            Callback,
            Callback
        );
    }
    void FUserAccessTokenDomain::UnsubscribeContributions(

        Gs2::Core::Domain::CallbackID CallbackID, const TOptional<FString> CounterName
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::GlobalCounter::Model::FContribution::TypeName,
            Gs2::GlobalCounter::Model::Cache::FContributionCache::CreateCacheParentKey(
                NamespaceName,
                AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
                AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
            ),
            CallbackID
        );
    }
    class FUserAccessTokenDomain::FCollectContributionsTask : public Gs2::Core::Util::TGs2Future<TArray<Gs2::GlobalCounter::Model::FContributionPtr>>, public TSharedFromThis<FCollectContributionsTask>
    {
        const TSharedPtr<FUserAccessTokenDomain> Self;
        const TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> OnCollected;
    const TOptional<FString> QueryCounterName;
    public:
        explicit FCollectContributionsTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> OnCollected,const TOptional<FString> CounterName) : Self(Self), OnCollected(OnCollected), QueryCounterName(CounterName) {}
        FCollectContributionsTask(const FCollectContributionsTask& From) : TGs2Future(From), Self(From.Self), OnCollected(From.OnCollected), QueryCounterName(From.QueryCounterName) {}
        virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<TArray<Gs2::GlobalCounter::Model::FContributionPtr>>> Result) override
        {
            TArray<Gs2::GlobalCounter::Model::FContributionPtr> Items;
            auto Iterator = Self->Contributions(QueryCounterName)->begin();
            while (Iterator.HasNext())
            {
                if (Iterator.IsError()) return Iterator.Error();
                if (Iterator.IsCurrentValid()) Items.Add(Iterator.Current());
                ++Iterator;
            }
            if (Iterator.IsError()) return Iterator.Error();
            *Result = MakeShared<TArray<Gs2::GlobalCounter::Model::FContributionPtr>>(Items);
            if (OnCollected) OnCollected(Items);
            return nullptr;
        }
    };

    Gs2::Core::Domain::CallbackID FUserAccessTokenDomain::SubscribeContributions(
        TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = this->Gs2;
        const TWeakPtr<GlobalCounter::Domain::FGs2GlobalCounterDomain> WeakService = this->Service;
        const auto SourceToken = this->AccessToken;
        const TOptional<FString> RegisteredUserId = SourceToken.IsValid() ? TOptional<FString>(SourceToken->GetUserId()) : TOptional<FString>();
        const int32 RegisteredTimeOffset = SourceToken.IsValid() ? SourceToken->GetTimeOffset().Get(0) : 0;
        const auto QueryNamespaceName = NamespaceName;
        const auto QueryCounterName = CounterName;
        const auto Parent = Gs2::GlobalCounter::Model::Cache::FContributionCache::CreateCacheParentKey(
        NamespaceName,
        AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
        AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
    );
        return Gs2->Cache->ListSubscribeTyped(
            Gs2::GlobalCounter::Model::FContribution::TypeName,
            Parent,
            [Callback, WeakGs2](const TArray<FGs2ObjectPtr>& Values)
            {
                if (!WeakGs2.Pin().IsValid()) return;
                TArray<Gs2::GlobalCounter::Model::FContributionPtr> TypedValues;
                for (const auto& Value : Values) if (Value.IsValid()) TypedValues.Add(StaticCastSharedPtr<Gs2::GlobalCounter::Model::FContribution>(Value));
                Callback(TypedValues);
            },
            [WeakGs2, WeakService, Callback, QueryNamespaceName, QueryCounterName, SourceToken, RegisteredUserId, RegisteredTimeOffset]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid() || !SourceToken.IsValid() || !RegisteredUserId.IsSet()) return;
                const auto TokenSnapshot = MakeShared<Gs2::Auth::Model::FAccessToken>(*SourceToken);
                if (TokenSnapshot->GetUserId() != RegisteredUserId || TokenSnapshot->GetTimeOffset().Get(0) != RegisteredTimeOffset) return;
                const auto Domain = MakeShared<FUserAccessTokenDomain>(Owner, WeakService.Pin(), QueryNamespaceName, TokenSnapshot);
                const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectContributionsTask>>(Domain, Callback, QueryCounterName);
                Task->StartBackgroundTask();
            }
        );
    }

    void FUserAccessTokenDomain::InvalidateContributions(const TOptional<FString> CounterName)
    {
        Gs2->Cache->ClearListCache(
            Gs2::GlobalCounter::Model::FContribution::TypeName,
            Gs2::GlobalCounter::Model::Cache::FContributionCache::CreateCacheParentKey(
        NamespaceName,
        AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
        AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
    )
        );
    }

    FUserAccessTokenDomain::FSubscribeContributionsWithInitialCallTask::FSubscribeContributionsWithInitialCallTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName) : Self(Self), Callback(Callback), QueryCounterName(CounterName) {}
    FUserAccessTokenDomain::FSubscribeContributionsWithInitialCallTask::FSubscribeContributionsWithInitialCallTask(const FSubscribeContributionsWithInitialCallTask& From) : TGs2Future(From), Self(From.Self), Callback(From.Callback), QueryCounterName(From.QueryCounterName) {}
    Gs2::Core::Model::FGs2ErrorPtr FUserAccessTokenDomain::FSubscribeContributionsWithInitialCallTask::Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result)
    {
        const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectContributionsTask>>(Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)>(), QueryCounterName);
        Task->StartSynchronousTask(); Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Values = Task->GetTask().Result();
        const auto CallbackId = Self->SubscribeContributions(Callback, QueryCounterName);
        Callback(*Values); *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }
    TSharedPtr<FAsyncTask<FUserAccessTokenDomain::FSubscribeContributionsWithInitialCallTask>> FUserAccessTokenDomain::SubscribeContributionsWithInitialCall(TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName)
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeContributionsWithInitialCallTask>>(this->AsShared(), Callback, CounterName);
    }

    TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionAccessTokenDomain> FUserAccessTokenDomain::Contribution(
        const FString CounterName,
        const FString TargetId,
        const int64 Season
    )
    {
        return MakeShared<Gs2::GlobalCounter::Domain::Model::FContributionAccessTokenDomain>(
            Gs2,
            Service,
            NamespaceName,
            AccessToken,
            CounterName == TEXT("") ? TOptional<FString>() : TOptional<FString>(CounterName),
            TargetId == TEXT("") ? TOptional<FString>() : TOptional<FString>(TargetId),
            Season
        );
    }

    Gs2::GlobalCounter::Domain::Iterator::FDescribeReceivedRewardsIteratorPtr FUserAccessTokenDomain::ReceivedRewards(
        const TOptional<FString> CounterName
    ) const
    {
        return MakeShared<Gs2::GlobalCounter::Domain::Iterator::FDescribeReceivedRewardsIterator>(
            Gs2,
            Client,
            NamespaceName,
            AccessToken,
            CounterName
        );
    }

    Gs2::Core::Domain::CallbackID FUserAccessTokenDomain::SubscribeReceivedRewards(
    TFunction<void()> Callback, const TOptional<FString> CounterName
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(
                NamespaceName,
                AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
                AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
            ),
            Callback,
            Callback
        );
    }
    void FUserAccessTokenDomain::UnsubscribeReceivedRewards(

        Gs2::Core::Domain::CallbackID CallbackID, const TOptional<FString> CounterName
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(
                NamespaceName,
                AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
                AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
            ),
            CallbackID
        );
    }
    class FUserAccessTokenDomain::FCollectReceivedRewardsTask : public Gs2::Core::Util::TGs2Future<TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>>, public TSharedFromThis<FCollectReceivedRewardsTask>
    {
        const TSharedPtr<FUserAccessTokenDomain> Self;
        const TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> OnCollected;
    const TOptional<FString> QueryCounterName;
    public:
        explicit FCollectReceivedRewardsTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> OnCollected,const TOptional<FString> CounterName) : Self(Self), OnCollected(OnCollected), QueryCounterName(CounterName) {}
        FCollectReceivedRewardsTask(const FCollectReceivedRewardsTask& From) : TGs2Future(From), Self(From.Self), OnCollected(From.OnCollected), QueryCounterName(From.QueryCounterName) {}
        virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>>> Result) override
        {
            TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr> Items;
            auto Iterator = Self->ReceivedRewards(QueryCounterName)->begin();
            while (Iterator.HasNext())
            {
                if (Iterator.IsError()) return Iterator.Error();
                if (Iterator.IsCurrentValid()) Items.Add(Iterator.Current());
                ++Iterator;
            }
            if (Iterator.IsError()) return Iterator.Error();
            *Result = MakeShared<TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>>(Items);
            if (OnCollected) OnCollected(Items);
            return nullptr;
        }
    };

    Gs2::Core::Domain::CallbackID FUserAccessTokenDomain::SubscribeReceivedRewards(
        TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = this->Gs2;
        const TWeakPtr<GlobalCounter::Domain::FGs2GlobalCounterDomain> WeakService = this->Service;
        const auto SourceToken = this->AccessToken;
        const TOptional<FString> RegisteredUserId = SourceToken.IsValid() ? TOptional<FString>(SourceToken->GetUserId()) : TOptional<FString>();
        const int32 RegisteredTimeOffset = SourceToken.IsValid() ? SourceToken->GetTimeOffset().Get(0) : 0;
        const auto QueryNamespaceName = NamespaceName;
        const auto QueryCounterName = CounterName;
        const auto Parent = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(
        NamespaceName,
        AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
        AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
    );
        return Gs2->Cache->ListSubscribeTyped(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            Parent,
            [Callback, WeakGs2](const TArray<FGs2ObjectPtr>& Values)
            {
                if (!WeakGs2.Pin().IsValid()) return;
                TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr> TypedValues;
                for (const auto& Value : Values) if (Value.IsValid()) TypedValues.Add(StaticCastSharedPtr<Gs2::GlobalCounter::Model::FReceivedReward>(Value));
                Callback(TypedValues);
            },
            [WeakGs2, WeakService, Callback, QueryNamespaceName, QueryCounterName, SourceToken, RegisteredUserId, RegisteredTimeOffset]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid() || !SourceToken.IsValid() || !RegisteredUserId.IsSet()) return;
                const auto TokenSnapshot = MakeShared<Gs2::Auth::Model::FAccessToken>(*SourceToken);
                if (TokenSnapshot->GetUserId() != RegisteredUserId || TokenSnapshot->GetTimeOffset().Get(0) != RegisteredTimeOffset) return;
                const auto Domain = MakeShared<FUserAccessTokenDomain>(Owner, WeakService.Pin(), QueryNamespaceName, TokenSnapshot);
                const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectReceivedRewardsTask>>(Domain, Callback, QueryCounterName);
                Task->StartBackgroundTask();
            }
        );
    }

    void FUserAccessTokenDomain::InvalidateReceivedRewards(const TOptional<FString> CounterName)
    {
        Gs2->Cache->ClearListCache(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(
        NamespaceName,
        AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
        AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
    )
        );
    }

    FUserAccessTokenDomain::FSubscribeReceivedRewardsWithInitialCallTask::FSubscribeReceivedRewardsWithInitialCallTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName) : Self(Self), Callback(Callback), QueryCounterName(CounterName) {}
    FUserAccessTokenDomain::FSubscribeReceivedRewardsWithInitialCallTask::FSubscribeReceivedRewardsWithInitialCallTask(const FSubscribeReceivedRewardsWithInitialCallTask& From) : TGs2Future(From), Self(From.Self), Callback(From.Callback), QueryCounterName(From.QueryCounterName) {}
    Gs2::Core::Model::FGs2ErrorPtr FUserAccessTokenDomain::FSubscribeReceivedRewardsWithInitialCallTask::Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result)
    {
        const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectReceivedRewardsTask>>(Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)>(), QueryCounterName);
        Task->StartSynchronousTask(); Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Values = Task->GetTask().Result();
        const auto CallbackId = Self->SubscribeReceivedRewards(Callback, QueryCounterName);
        Callback(*Values); *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }
    TSharedPtr<FAsyncTask<FUserAccessTokenDomain::FSubscribeReceivedRewardsWithInitialCallTask>> FUserAccessTokenDomain::SubscribeReceivedRewardsWithInitialCall(TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName)
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeReceivedRewardsWithInitialCallTask>>(this->AsShared(), Callback, CounterName);
    }

    TSharedPtr<Gs2::GlobalCounter::Domain::Model::FReceivedRewardAccessTokenDomain> FUserAccessTokenDomain::ReceivedReward(
        const FString CounterName,
        const FString TargetId,
        const int64 Season
    )
    {
        return MakeShared<Gs2::GlobalCounter::Domain::Model::FReceivedRewardAccessTokenDomain>(
            Gs2,
            Service,
            NamespaceName,
            AccessToken,
            CounterName == TEXT("") ? TOptional<FString>() : TOptional<FString>(CounterName),
            TargetId == TEXT("") ? TOptional<FString>() : TOptional<FString>(TargetId),
            Season
        );
    }

    FString FUserAccessTokenDomain::CreateCacheParentKey(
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

    FString FUserAccessTokenDomain::CreateCacheKey(
        TOptional<FString> UserId
    )
    {
        return FString("") +
            (UserId.IsSet() ? *UserId : "null");
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif
