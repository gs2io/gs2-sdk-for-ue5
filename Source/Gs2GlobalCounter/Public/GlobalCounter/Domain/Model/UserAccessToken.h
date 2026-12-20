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

// ReSharper disable CppUnusedIncludeDirective

#pragma once

#include "Core/Domain/Gs2Core.h"
#include "Auth/Gs2Auth.h"
#include "GlobalCounter/Gs2GlobalCounter.h"
#include "GlobalCounter/Domain/Iterator/DescribeNamespacesIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeContributionsIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeContributionsByUserIdIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeReceivedRewardsIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeReceivedRewardsByUserIdIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeCounterModelMastersIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeCounterModelsIterator.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::GlobalCounter::Domain
{
    class FGs2GlobalCounterDomain;
    typedef TSharedPtr<FGs2GlobalCounterDomain> FGs2GlobalCounterDomainPtr;
}

namespace Gs2::GlobalCounter::Domain::Model
{
    class FNamespaceDomain;
    class FCounterDomain;
    class FContributionDomain;
    class FContributionAccessTokenDomain;
    class FReceivedRewardDomain;
    class FReceivedRewardAccessTokenDomain;
    class FCounterModelMasterDomain;
    class FCurrentCounterMasterDomain;
    class FCounterModelDomain;
    class FUserDomain;
    class FUserAccessTokenDomain;

    class GS2GLOBALCOUNTER_API FUserAccessTokenDomain:
        public TSharedFromThis<FUserAccessTokenDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr Service;
        const Gs2::GlobalCounter::FGs2GlobalCounterRestClientPtr Client;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::GlobalCounter::Model::FAcquireAction>>> AcquireActions;
        TOptional<FString> NextPageToken;
        TSharedPtr<TArray<TSharedPtr<Gs2::GlobalCounter::Model::FAcquireAction>>> GetAcquireActions() const
        {
            return AcquireActions;
        }
        TOptional<FString> GetNextPageToken() const
        {
            return NextPageToken;
        }
        TOptional<FString> NamespaceName;
        Gs2::Auth::Model::FAccessTokenPtr AccessToken;
        TOptional<FString> UserId() const { return AccessToken->GetUserId(); }
    private:

        FString ParentKey;

    public:

        FUserAccessTokenDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const Gs2::Auth::Model::FAccessTokenPtr& AccessToken
            // ReSharper disable once CppMemberInitializersOrder
        );

        FUserAccessTokenDomain(
            const FUserAccessTokenDomain& From
        );



        class GS2GLOBALCOUNTER_API FReceiveRewardTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::FTransactionAccessTokenDomain>,
            public TSharedFromThis<FReceiveRewardTask>
        {
            const TSharedPtr<FUserAccessTokenDomain> Self;
            const Request::FReceiveRewardRequestPtr Request;
            bool SpeculativeExecute;
        public:
            explicit FReceiveRewardTask(
                const TSharedPtr<FUserAccessTokenDomain>& Self,
                const Request::FReceiveRewardRequestPtr Request,
                bool SpeculativeExecute
            );

            FReceiveRewardTask(
                const FReceiveRewardTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::FTransactionAccessTokenDomain>> Result
            ) override;
        };
        friend FReceiveRewardTask;

        TSharedPtr<FAsyncTask<FReceiveRewardTask>> ReceiveReward(
            Request::FReceiveRewardRequestPtr Request,
            bool SpeculativeExecute = true
        );

        Gs2::GlobalCounter::Domain::Iterator::FDescribeContributionsIteratorPtr Contributions(
            const TOptional<FString> CounterName = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeContributions(
            TFunction<void()> Callback, const TOptional<FString> CounterName = TOptional<FString>()
        );

        class FCollectContributionsTask;

        Gs2::Core::Domain::CallbackID SubscribeContributions(
            TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName = TOptional<FString>()
        );

        void InvalidateContributions(const TOptional<FString> CounterName = TOptional<FString>());

        class GS2GLOBALCOUNTER_API FSubscribeContributionsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeContributionsWithInitialCallTask>
        {
            const TSharedPtr<FUserAccessTokenDomain> Self;
            const TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback;
        const TOptional<FString> QueryCounterName;
        public:
            FSubscribeContributionsWithInitialCallTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName);
            FSubscribeContributionsWithInitialCallTask(const FSubscribeContributionsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeContributionsWithInitialCallTask>> SubscribeContributionsWithInitialCall(
            TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName = TOptional<FString>()
        );
        void UnsubscribeContributions(

            Gs2::Core::Domain::CallbackID CallbackID, const TOptional<FString> CounterName = TOptional<FString>()
        );

        TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionAccessTokenDomain> Contribution(
            const FString CounterName,
            const FString TargetId,
            const int64 Season
        );

        Gs2::GlobalCounter::Domain::Iterator::FDescribeReceivedRewardsIteratorPtr ReceivedRewards(
            const TOptional<FString> CounterName = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeReceivedRewards(
            TFunction<void()> Callback, const TOptional<FString> CounterName = TOptional<FString>()
        );

        class FCollectReceivedRewardsTask;

        Gs2::Core::Domain::CallbackID SubscribeReceivedRewards(
            TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName = TOptional<FString>()
        );

        void InvalidateReceivedRewards(const TOptional<FString> CounterName = TOptional<FString>());

        class GS2GLOBALCOUNTER_API FSubscribeReceivedRewardsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeReceivedRewardsWithInitialCallTask>
        {
            const TSharedPtr<FUserAccessTokenDomain> Self;
            const TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback;
        const TOptional<FString> QueryCounterName;
        public:
            FSubscribeReceivedRewardsWithInitialCallTask(const TSharedPtr<FUserAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName);
            FSubscribeReceivedRewardsWithInitialCallTask(const FSubscribeReceivedRewardsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeReceivedRewardsWithInitialCallTask>> SubscribeReceivedRewardsWithInitialCall(
            TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName = TOptional<FString>()
        );
        void UnsubscribeReceivedRewards(

            Gs2::Core::Domain::CallbackID CallbackID, const TOptional<FString> CounterName = TOptional<FString>()
        );

        TSharedPtr<Gs2::GlobalCounter::Domain::Model::FReceivedRewardAccessTokenDomain> ReceivedReward(
            const FString CounterName,
            const FString TargetId,
            const int64 Season
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> UserId,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> UserId
        );

    };

    typedef TSharedPtr<FUserAccessTokenDomain> FUserAccessTokenDomainPtr;
}
