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

#include "SeasonRating/Domain/Model/UserAccessToken.h"
#include "SeasonRating/Domain/Model/User.h"
#include "SeasonRating/Domain/Model/Namespace.h"
#include "SeasonRating/Domain/Model/MatchSession.h"
#include "SeasonRating/Domain/Model/SeasonModelMaster.h"
#include "SeasonRating/Domain/Model/SeasonModel.h"
#include "SeasonRating/Domain/Model/CurrentSeasonModelMaster.h"
#include "SeasonRating/Domain/Model/Ballot.h"
#include "SeasonRating/Domain/Model/BallotAccessToken.h"
#include "SeasonRating/Domain/Model/Vote.h"
#include "SeasonRating/Domain/Model/User.h"
#include "SeasonRating/Domain/Model/UserAccessToken.h"
#include "SeasonRating/Domain/Model/Participation.h"
#include "SeasonRating/Domain/Model/ParticipationAccessToken.h"
#include "SeasonRating/Domain/Model/ReceivedSeasonReward.h"
#include "SeasonRating/Domain/Model/ReceivedSeasonRewardAccessToken.h"
#include "SeasonRating/Model/Cache/ReceivedSeasonReward.h"
#include "SeasonRating/Model/Cache/Ballot.h"
#include "SeasonRating/Model/Cache/Participation.h"
#include "SeasonRating/Model/Cache/SeasonModel.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionAccessTokenDomain.h"

namespace Gs2::SeasonRating::Domain::Model
{

    FUserAccessTokenDomain::FUserAccessTokenDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const SeasonRating::Domain::FGs2SeasonRatingDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::SeasonRating::FGs2SeasonRatingRestClient>(Gs2->RestSession)),
        NamespaceName(NamespaceName),
        AccessToken(AccessToken),
        ParentKey(Gs2::SeasonRating::Domain::Model::FNamespaceDomain::CreateCacheParentKey(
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

    TSharedPtr<Gs2::SeasonRating::Domain::Model::FBallotAccessTokenDomain> FUserAccessTokenDomain::Ballot(
        const FString SeasonName,
        const FString SessionName,
        const int32 NumberOfPlayer,
        const FString KeyId
    )
    {
        return MakeShared<Gs2::SeasonRating::Domain::Model::FBallotAccessTokenDomain>(
            Gs2,
            Service,
            NamespaceName,
            AccessToken,
            SeasonName == TEXT("") ? TOptional<FString>() : TOptional<FString>(SeasonName),
            SessionName == TEXT("") ? TOptional<FString>() : TOptional<FString>(SessionName),
            NumberOfPlayer,
            KeyId == TEXT("") ? TOptional<FString>() : TOptional<FString>(KeyId)
        );
    }

    Gs2::SeasonRating::Domain::Iterator::FDescribeParticipationsIteratorPtr FUserAccessTokenDomain::Participations(
    ) const
    {
        return MakeShared<Gs2::SeasonRating::Domain::Iterator::FDescribeParticipationsIterator>(
            Gs2,
            Client,
            NamespaceName,
            AccessToken
        );
    }

    Gs2::Core::Domain::CallbackID FUserAccessTokenDomain::SubscribeParticipations(
    TFunction<void()> Callback
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::SeasonRating::Model::FParticipation::TypeName,
            Gs2::SeasonRating::Model::Cache::FParticipationCache::CreateCacheParentKey(
                NamespaceName,
                AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
                AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
            ),
            Callback,
            Callback
        );
    }
    void FUserAccessTokenDomain::UnsubscribeParticipations(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::SeasonRating::Model::FParticipation::TypeName,
            Gs2::SeasonRating::Model::Cache::FParticipationCache::CreateCacheParentKey(
                NamespaceName,
                AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
                AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
            ),
            CallbackID
        );
    }
    class FUserAccessTokenDomain::FCollectParticipationsTask : public Gs2::Core::Util::TGs2Future<TArray<Gs2::SeasonRating::Model::FParticipationPtr>>, public TSharedFromThis<FCollectParticipationsTask>
    {
        const TSharedPtr<FUserAccessTokenDomain> Self;
        const TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)> OnCollected;

    public:
        explicit FCollectParticipationsTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)> OnCollected) : Self(Self), OnCollected(OnCollected) {}
        FCollectParticipationsTask(const FCollectParticipationsTask& From) : TGs2Future(From), Self(From.Self), OnCollected(From.OnCollected) {}
        virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<TArray<Gs2::SeasonRating::Model::FParticipationPtr>>> Result) override
        {
            TArray<Gs2::SeasonRating::Model::FParticipationPtr> Items;
            auto Iterator = Self->Participations()->begin();
            while (Iterator.HasNext())
            {
                if (Iterator.IsError()) return Iterator.Error();
                if (Iterator.IsCurrentValid()) Items.Add(Iterator.Current());
                ++Iterator;
            }
            if (Iterator.IsError()) return Iterator.Error();
            *Result = MakeShared<TArray<Gs2::SeasonRating::Model::FParticipationPtr>>(Items);
            if (OnCollected) OnCollected(Items);
            return nullptr;
        }
    };

    Gs2::Core::Domain::CallbackID FUserAccessTokenDomain::SubscribeParticipations(
        TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)> Callback
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = this->Gs2;
        const TWeakPtr<SeasonRating::Domain::FGs2SeasonRatingDomain> WeakService = this->Service;
        const auto SourceToken = this->AccessToken;
        const TOptional<FString> RegisteredUserId = SourceToken.IsValid() ? TOptional<FString>(SourceToken->GetUserId()) : TOptional<FString>();
        const int32 RegisteredTimeOffset = SourceToken.IsValid() ? SourceToken->GetTimeOffset().Get(0) : 0;
        const auto QueryNamespaceName = NamespaceName;
        const auto Parent = Gs2::SeasonRating::Model::Cache::FParticipationCache::CreateCacheParentKey(
        NamespaceName,
        AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
        AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
    );
        return Gs2->Cache->ListSubscribeTyped(
            Gs2::SeasonRating::Model::FParticipation::TypeName,
            Parent,
            [Callback, WeakGs2](const TArray<FGs2ObjectPtr>& Values)
            {
                if (!WeakGs2.Pin().IsValid()) return;
                TArray<Gs2::SeasonRating::Model::FParticipationPtr> TypedValues;
                for (const auto& Value : Values) if (Value.IsValid()) TypedValues.Add(StaticCastSharedPtr<Gs2::SeasonRating::Model::FParticipation>(Value));
                Callback(TypedValues);
            },
            [WeakGs2, WeakService, Callback, QueryNamespaceName, SourceToken, RegisteredUserId, RegisteredTimeOffset]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid() || !SourceToken.IsValid() || !RegisteredUserId.IsSet()) return;
                const auto TokenSnapshot = MakeShared<Gs2::Auth::Model::FAccessToken>(*SourceToken);
                if (TokenSnapshot->GetUserId() != RegisteredUserId || TokenSnapshot->GetTimeOffset().Get(0) != RegisteredTimeOffset) return;
                const auto Domain = MakeShared<FUserAccessTokenDomain>(Owner, WeakService.Pin(), QueryNamespaceName, TokenSnapshot);
                const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectParticipationsTask>>(Domain, Callback);
                Task->StartBackgroundTask();
            }
        );
    }

    void FUserAccessTokenDomain::InvalidateParticipations()
    {
        Gs2->Cache->ClearListCache(
            Gs2::SeasonRating::Model::FParticipation::TypeName,
            Gs2::SeasonRating::Model::Cache::FParticipationCache::CreateCacheParentKey(
        NamespaceName,
        AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
        AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
    )
        );
    }

    FUserAccessTokenDomain::FSubscribeParticipationsWithInitialCallTask::FSubscribeParticipationsWithInitialCallTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)> Callback) : Self(Self), Callback(Callback) {}
    FUserAccessTokenDomain::FSubscribeParticipationsWithInitialCallTask::FSubscribeParticipationsWithInitialCallTask(const FSubscribeParticipationsWithInitialCallTask& From) : TGs2Future(From), Self(From.Self), Callback(From.Callback) {}
    Gs2::Core::Model::FGs2ErrorPtr FUserAccessTokenDomain::FSubscribeParticipationsWithInitialCallTask::Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result)
    {
        const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectParticipationsTask>>(Self, TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)>());
        Task->StartSynchronousTask(); Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Values = Task->GetTask().Result();
        const auto CallbackId = Self->SubscribeParticipations(Callback);
        Callback(*Values); *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }
    TSharedPtr<FAsyncTask<FUserAccessTokenDomain::FSubscribeParticipationsWithInitialCallTask>> FUserAccessTokenDomain::SubscribeParticipationsWithInitialCall(TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)> Callback)
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeParticipationsWithInitialCallTask>>(this->AsShared(), Callback);
    }

    TSharedPtr<Gs2::SeasonRating::Domain::Model::FParticipationAccessTokenDomain> FUserAccessTokenDomain::Participation(
        const FString SeasonName
    )
    {
        return MakeShared<Gs2::SeasonRating::Domain::Model::FParticipationAccessTokenDomain>(
            Gs2,
            Service,
            NamespaceName,
            AccessToken,
            SeasonName == TEXT("") ? TOptional<FString>() : TOptional<FString>(SeasonName)
        );
    }

    Gs2::SeasonRating::Domain::Iterator::FDescribeReceivedSeasonRewardsIteratorPtr FUserAccessTokenDomain::ReceivedSeasonRewards(
    ) const
    {
        return MakeShared<Gs2::SeasonRating::Domain::Iterator::FDescribeReceivedSeasonRewardsIterator>(
            Gs2,
            Client,
            NamespaceName,
            AccessToken
        );
    }

    Gs2::Core::Domain::CallbackID FUserAccessTokenDomain::SubscribeReceivedSeasonRewards(
    TFunction<void()> Callback
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::SeasonRating::Model::FReceivedSeasonReward::TypeName,
            Gs2::SeasonRating::Model::Cache::FReceivedSeasonRewardCache::CreateCacheParentKey(
                NamespaceName,
                AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
                AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
            ),
            Callback,
            Callback
        );
    }
    void FUserAccessTokenDomain::UnsubscribeReceivedSeasonRewards(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::SeasonRating::Model::FReceivedSeasonReward::TypeName,
            Gs2::SeasonRating::Model::Cache::FReceivedSeasonRewardCache::CreateCacheParentKey(
                NamespaceName,
                AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
                AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
            ),
            CallbackID
        );
    }
    class FUserAccessTokenDomain::FCollectReceivedSeasonRewardsTask : public Gs2::Core::Util::TGs2Future<TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>>, public TSharedFromThis<FCollectReceivedSeasonRewardsTask>
    {
        const TSharedPtr<FUserAccessTokenDomain> Self;
        const TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)> OnCollected;

    public:
        explicit FCollectReceivedSeasonRewardsTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)> OnCollected) : Self(Self), OnCollected(OnCollected) {}
        FCollectReceivedSeasonRewardsTask(const FCollectReceivedSeasonRewardsTask& From) : TGs2Future(From), Self(From.Self), OnCollected(From.OnCollected) {}
        virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>>> Result) override
        {
            TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr> Items;
            auto Iterator = Self->ReceivedSeasonRewards()->begin();
            while (Iterator.HasNext())
            {
                if (Iterator.IsError()) return Iterator.Error();
                if (Iterator.IsCurrentValid()) Items.Add(Iterator.Current());
                ++Iterator;
            }
            if (Iterator.IsError()) return Iterator.Error();
            *Result = MakeShared<TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>>(Items);
            if (OnCollected) OnCollected(Items);
            return nullptr;
        }
    };

    Gs2::Core::Domain::CallbackID FUserAccessTokenDomain::SubscribeReceivedSeasonRewards(
        TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)> Callback
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = this->Gs2;
        const TWeakPtr<SeasonRating::Domain::FGs2SeasonRatingDomain> WeakService = this->Service;
        const auto SourceToken = this->AccessToken;
        const TOptional<FString> RegisteredUserId = SourceToken.IsValid() ? TOptional<FString>(SourceToken->GetUserId()) : TOptional<FString>();
        const int32 RegisteredTimeOffset = SourceToken.IsValid() ? SourceToken->GetTimeOffset().Get(0) : 0;
        const auto QueryNamespaceName = NamespaceName;
        const auto Parent = Gs2::SeasonRating::Model::Cache::FReceivedSeasonRewardCache::CreateCacheParentKey(
        NamespaceName,
        AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
        AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
    );
        return Gs2->Cache->ListSubscribeTyped(
            Gs2::SeasonRating::Model::FReceivedSeasonReward::TypeName,
            Parent,
            [Callback, WeakGs2](const TArray<FGs2ObjectPtr>& Values)
            {
                if (!WeakGs2.Pin().IsValid()) return;
                TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr> TypedValues;
                for (const auto& Value : Values) if (Value.IsValid()) TypedValues.Add(StaticCastSharedPtr<Gs2::SeasonRating::Model::FReceivedSeasonReward>(Value));
                Callback(TypedValues);
            },
            [WeakGs2, WeakService, Callback, QueryNamespaceName, SourceToken, RegisteredUserId, RegisteredTimeOffset]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid() || !SourceToken.IsValid() || !RegisteredUserId.IsSet()) return;
                const auto TokenSnapshot = MakeShared<Gs2::Auth::Model::FAccessToken>(*SourceToken);
                if (TokenSnapshot->GetUserId() != RegisteredUserId || TokenSnapshot->GetTimeOffset().Get(0) != RegisteredTimeOffset) return;
                const auto Domain = MakeShared<FUserAccessTokenDomain>(Owner, WeakService.Pin(), QueryNamespaceName, TokenSnapshot);
                const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectReceivedSeasonRewardsTask>>(Domain, Callback);
                Task->StartBackgroundTask();
            }
        );
    }

    void FUserAccessTokenDomain::InvalidateReceivedSeasonRewards()
    {
        Gs2->Cache->ClearListCache(
            Gs2::SeasonRating::Model::FReceivedSeasonReward::TypeName,
            Gs2::SeasonRating::Model::Cache::FReceivedSeasonRewardCache::CreateCacheParentKey(
        NamespaceName,
        AccessToken.IsValid() ? AccessToken->GetUserId() : TOptional<FString>(),
        AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
    )
        );
    }

    FUserAccessTokenDomain::FSubscribeReceivedSeasonRewardsWithInitialCallTask::FSubscribeReceivedSeasonRewardsWithInitialCallTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)> Callback) : Self(Self), Callback(Callback) {}
    FUserAccessTokenDomain::FSubscribeReceivedSeasonRewardsWithInitialCallTask::FSubscribeReceivedSeasonRewardsWithInitialCallTask(const FSubscribeReceivedSeasonRewardsWithInitialCallTask& From) : TGs2Future(From), Self(From.Self), Callback(From.Callback) {}
    Gs2::Core::Model::FGs2ErrorPtr FUserAccessTokenDomain::FSubscribeReceivedSeasonRewardsWithInitialCallTask::Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result)
    {
        const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectReceivedSeasonRewardsTask>>(Self, TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)>());
        Task->StartSynchronousTask(); Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Values = Task->GetTask().Result();
        const auto CallbackId = Self->SubscribeReceivedSeasonRewards(Callback);
        Callback(*Values); *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }
    TSharedPtr<FAsyncTask<FUserAccessTokenDomain::FSubscribeReceivedSeasonRewardsWithInitialCallTask>> FUserAccessTokenDomain::SubscribeReceivedSeasonRewardsWithInitialCall(TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)> Callback)
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeReceivedSeasonRewardsWithInitialCallTask>>(this->AsShared(), Callback);
    }

    TSharedPtr<Gs2::SeasonRating::Domain::Model::FReceivedSeasonRewardAccessTokenDomain> FUserAccessTokenDomain::ReceivedSeasonReward(
        const FString SeasonName
    )
    {
        return MakeShared<Gs2::SeasonRating::Domain::Model::FReceivedSeasonRewardAccessTokenDomain>(
            Gs2,
            Service,
            NamespaceName,
            AccessToken,
            SeasonName == TEXT("") ? TOptional<FString>() : TOptional<FString>(SeasonName)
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
