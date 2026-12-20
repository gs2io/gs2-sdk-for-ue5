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

    class GS2GLOBALCOUNTER_API FUserDomain:
        public TSharedFromThis<FUserDomain>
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
        TOptional<FString> UserId;
    private:

        FString ParentKey;

    public:

        FUserDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> UserId
            // ReSharper disable once CppMemberInitializersOrder
        );

        FUserDomain(
            const FUserDomain& From
        );



        class GS2GLOBALCOUNTER_API FIncreaseTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Domain::Model::FContributionDomain>,
            public TSharedFromThis<FIncreaseTask>
        {
            const TSharedPtr<FUserDomain> Self;
            const Request::FIncreaseByUserIdRequestPtr Request;
        public:
            explicit FIncreaseTask(
                const TSharedPtr<FUserDomain>& Self,
                const Request::FIncreaseByUserIdRequestPtr Request
            );

            FIncreaseTask(
                const FIncreaseTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain>> Result
            ) override;
        };
        friend FIncreaseTask;

        TSharedPtr<FAsyncTask<FIncreaseTask>> Increase(
            Request::FIncreaseByUserIdRequestPtr Request
        );



        class GS2GLOBALCOUNTER_API FCountUpTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Domain::Model::FContributionDomain>,
            public TSharedFromThis<FCountUpTask>
        {
            const TSharedPtr<FUserDomain> Self;
            const Request::FCountUpByUserIdRequestPtr Request;
        public:
            explicit FCountUpTask(
                const TSharedPtr<FUserDomain>& Self,
                const Request::FCountUpByUserIdRequestPtr Request
            );

            FCountUpTask(
                const FCountUpTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain>> Result
            ) override;
        };
        friend FCountUpTask;

        TSharedPtr<FAsyncTask<FCountUpTask>> CountUp(
            Request::FCountUpByUserIdRequestPtr Request
        );



        class GS2GLOBALCOUNTER_API FDecreaseTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Domain::Model::FContributionDomain>,
            public TSharedFromThis<FDecreaseTask>
        {
            const TSharedPtr<FUserDomain> Self;
            const Request::FDecreaseByUserIdRequestPtr Request;
        public:
            explicit FDecreaseTask(
                const TSharedPtr<FUserDomain>& Self,
                const Request::FDecreaseByUserIdRequestPtr Request
            );

            FDecreaseTask(
                const FDecreaseTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain>> Result
            ) override;
        };
        friend FDecreaseTask;

        TSharedPtr<FAsyncTask<FDecreaseTask>> Decrease(
            Request::FDecreaseByUserIdRequestPtr Request
        );



        class GS2GLOBALCOUNTER_API FVerifyContributionTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Domain::Model::FContributionDomain>,
            public TSharedFromThis<FVerifyContributionTask>
        {
            const TSharedPtr<FUserDomain> Self;
            const Request::FVerifyContributionByUserIdRequestPtr Request;
        public:
            explicit FVerifyContributionTask(
                const TSharedPtr<FUserDomain>& Self,
                const Request::FVerifyContributionByUserIdRequestPtr Request
            );

            FVerifyContributionTask(
                const FVerifyContributionTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain>> Result
            ) override;
        };
        friend FVerifyContributionTask;

        TSharedPtr<FAsyncTask<FVerifyContributionTask>> VerifyContribution(
            Request::FVerifyContributionByUserIdRequestPtr Request
        );



        class GS2GLOBALCOUNTER_API FReceiveRewardTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::FTransactionDomain>,
            public TSharedFromThis<FReceiveRewardTask>
        {
            const TSharedPtr<FUserDomain> Self;
            const Request::FReceiveRewardByUserIdRequestPtr Request;
        public:
            explicit FReceiveRewardTask(
                const TSharedPtr<FUserDomain>& Self,
                const Request::FReceiveRewardByUserIdRequestPtr Request
            );

            FReceiveRewardTask(
                const FReceiveRewardTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::FTransactionDomain>> Result
            ) override;
        };
        friend FReceiveRewardTask;

        TSharedPtr<FAsyncTask<FReceiveRewardTask>> ReceiveReward(
            Request::FReceiveRewardByUserIdRequestPtr Request
        );

        Gs2::GlobalCounter::Domain::Iterator::FDescribeContributionsByUserIdIteratorPtr Contributions(
            const TOptional<FString> CounterName = TOptional<FString>(),
            const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeContributions(
            TFunction<void()> Callback, const TOptional<FString> CounterName = TOptional<FString>()
        );

        class FCollectContributionsTask;

        Gs2::Core::Domain::CallbackID SubscribeContributions(
            TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName = TOptional<FString>(),const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );

        void InvalidateContributions(const TOptional<FString> CounterName = TOptional<FString>(),const TOptional<FString> TimeOffsetToken = TOptional<FString>());

        class GS2GLOBALCOUNTER_API FSubscribeContributionsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeContributionsWithInitialCallTask>
        {
            const TSharedPtr<FUserDomain> Self;
            const TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback;
        const TOptional<FString> QueryCounterName;const TOptional<FString> QueryTimeOffsetToken;
        public:
            FSubscribeContributionsWithInitialCallTask(const TSharedPtr<FUserDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken);
            FSubscribeContributionsWithInitialCallTask(const FSubscribeContributionsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeContributionsWithInitialCallTask>> SubscribeContributionsWithInitialCall(
            TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName = TOptional<FString>(),const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );
        void UnsubscribeContributions(

            Gs2::Core::Domain::CallbackID CallbackID, const TOptional<FString> CounterName = TOptional<FString>(), const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );

        TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain> Contribution(
            const FString CounterName,
            const FString TargetId,
            const int64 Season
        );

        Gs2::GlobalCounter::Domain::Iterator::FDescribeReceivedRewardsByUserIdIteratorPtr ReceivedRewards(
            const TOptional<FString> CounterName = TOptional<FString>(),
            const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeReceivedRewards(
            TFunction<void()> Callback, const TOptional<FString> CounterName = TOptional<FString>()
        );

        class FCollectReceivedRewardsTask;

        Gs2::Core::Domain::CallbackID SubscribeReceivedRewards(
            TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName = TOptional<FString>(),const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );

        void InvalidateReceivedRewards(const TOptional<FString> CounterName = TOptional<FString>(),const TOptional<FString> TimeOffsetToken = TOptional<FString>());

        class GS2GLOBALCOUNTER_API FSubscribeReceivedRewardsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeReceivedRewardsWithInitialCallTask>
        {
            const TSharedPtr<FUserDomain> Self;
            const TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback;
        const TOptional<FString> QueryCounterName;const TOptional<FString> QueryTimeOffsetToken;
        public:
            FSubscribeReceivedRewardsWithInitialCallTask(const TSharedPtr<FUserDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken);
            FSubscribeReceivedRewardsWithInitialCallTask(const FSubscribeReceivedRewardsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeReceivedRewardsWithInitialCallTask>> SubscribeReceivedRewardsWithInitialCall(
            TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName = TOptional<FString>(),const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );
        void UnsubscribeReceivedRewards(

            Gs2::Core::Domain::CallbackID CallbackID, const TOptional<FString> CounterName = TOptional<FString>(), const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );

        TSharedPtr<Gs2::GlobalCounter::Domain::Model::FReceivedRewardDomain> ReceivedReward(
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

    typedef TSharedPtr<FUserDomain> FUserDomainPtr;
}
