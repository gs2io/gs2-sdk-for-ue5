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

// ReSharper disable CppUnusedIncludeDirective

#pragma once

#include "Core/Domain/Gs2Core.h"
#include "Auth/Gs2Auth.h"
#include "Ranking2/Domain/Iterator/DescribeNamespacesIterator.h"
#include "Ranking2/Domain/Iterator/DescribeGlobalRankingModelsIterator.h"
#include "Ranking2/Domain/Iterator/DescribeGlobalRankingModelMastersIterator.h"
#include "Ranking2/Domain/Iterator/DescribeGlobalRankingScoresIterator.h"
#include "Ranking2/Domain/Iterator/DescribeGlobalRankingScoresByUserIdIterator.h"
#include "Ranking2/Domain/Iterator/DescribeGlobalRankingReceivedRewardsIterator.h"
#include "Ranking2/Domain/Iterator/DescribeGlobalRankingReceivedRewardsByUserIdIterator.h"
#include "Ranking2/Domain/Iterator/DescribeGlobalRankingsIterator.h"
#include "Ranking2/Domain/Iterator/DescribeGlobalRankingsByUserIdIterator.h"
#include "Ranking2/Domain/Iterator/DescribeClusterRankingModelsIterator.h"
#include "Ranking2/Domain/Iterator/DescribeClusterRankingModelMastersIterator.h"
#include "Ranking2/Domain/Iterator/DescribeClusterRankingScoresIterator.h"
#include "Ranking2/Domain/Iterator/DescribeClusterRankingScoresByUserIdIterator.h"
#include "Ranking2/Domain/Iterator/DescribeClusterRankingReceivedRewardsIterator.h"
#include "Ranking2/Domain/Iterator/DescribeClusterRankingReceivedRewardsByUserIdIterator.h"
#include "Ranking2/Domain/Iterator/DescribeClusterRankingsIterator.h"
#include "Ranking2/Domain/Iterator/DescribeClusterRankingsByUserIdIterator.h"
#include "Ranking2/Domain/Iterator/DescribeSubscribeRankingModelsIterator.h"
#include "Ranking2/Domain/Iterator/DescribeSubscribeRankingModelMastersIterator.h"
#include "Ranking2/Domain/Iterator/DescribeSubscribesIterator.h"
#include "Ranking2/Domain/Iterator/DescribeSubscribesByUserIdIterator.h"
#include "Ranking2/Domain/Iterator/DescribeSubscribeRankingScoresIterator.h"
#include "Ranking2/Domain/Iterator/DescribeSubscribeRankingScoresByUserIdIterator.h"
#include "Ranking2/Domain/Iterator/DescribeSubscribeRankingsIterator.h"
#include "Ranking2/Domain/Iterator/DescribeSubscribeRankingsByUserIdIterator.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::Ranking2::Domain
{
    class FGs2Ranking2Domain;
    typedef TSharedPtr<FGs2Ranking2Domain> FGs2Ranking2DomainPtr;
}

namespace Gs2::Ranking2::Domain::Model
{
    class FNamespaceDomain;
    class FGlobalRankingModelDomain;
    class FGlobalRankingModelMasterDomain;
    class FGlobalRankingScoreDomain;
    class FGlobalRankingScoreAccessTokenDomain;
    class FGlobalRankingReceivedRewardDomain;
    class FGlobalRankingReceivedRewardAccessTokenDomain;
    class FGlobalRankingSeasonDomain;
    class FGlobalRankingSeasonAccessTokenDomain;
    class FGlobalRankingDataDomain;
    class FGlobalRankingDataAccessTokenDomain;
    class FClusterRankingModelDomain;
    class FClusterRankingModelMasterDomain;
    class FClusterRankingScoreDomain;
    class FClusterRankingScoreAccessTokenDomain;
    class FClusterRankingReceivedRewardDomain;
    class FClusterRankingReceivedRewardAccessTokenDomain;
    class FClusterRankingSeasonDomain;
    class FClusterRankingSeasonAccessTokenDomain;
    class FClusterRankingDataDomain;
    class FClusterRankingDataAccessTokenDomain;
    class FSubscribeRankingModelDomain;
    class FSubscribeRankingModelMasterDomain;
    class FSubscribeRankingSeasonDomain;
    class FSubscribeRankingSeasonAccessTokenDomain;
    class FSubscribeDomain;
    class FSubscribeAccessTokenDomain;
    class FSubscribeRankingScoreDomain;
    class FSubscribeRankingScoreAccessTokenDomain;
    class FSubscribeRankingDataDomain;
    class FSubscribeRankingDataAccessTokenDomain;
    class FCurrentRankingMasterDomain;
    class FSubscribeUserDomain;
    class FSubscribeUserAccessTokenDomain;
    class FUserDomain;
    class FUserAccessTokenDomain;

    class GS2RANKING2_API FClusterRankingReceivedRewardDomain:
        public TSharedFromThis<FClusterRankingReceivedRewardDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const Ranking2::Domain::FGs2Ranking2DomainPtr Service;
        const Gs2::Ranking2::FGs2Ranking2RestClientPtr Client;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::Ranking2::Model::FAcquireAction>>> RevertAcquireActions;
        TSharedPtr<TArray<TSharedPtr<Gs2::Ranking2::Model::FAcquireAction>>> GetRevertAcquireActions() const
        {
            return RevertAcquireActions;
        }
        TSharedPtr<TArray<TSharedPtr<Gs2::Ranking2::Model::FAcquireAction>>> AcquireActions;
        TSharedPtr<TArray<TSharedPtr<Gs2::Ranking2::Model::FAcquireAction>>> GetAcquireActions() const
        {
            return AcquireActions;
        }
        TOptional<FString> NamespaceName;
        TOptional<FString> RankingName;
        TOptional<FString> ClusterName;
        TOptional<int64> Season;
        TOptional<FString> UserId;
    private:

        FString ParentKey;

    public:

        FClusterRankingReceivedRewardDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Ranking2::Domain::FGs2Ranking2DomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> RankingName,
            const TOptional<FString> ClusterName,
            const TOptional<int64> Season,
            const TOptional<FString> UserId
            // ReSharper disable once CppMemberInitializersOrder
        );

        FClusterRankingReceivedRewardDomain(
            const FClusterRankingReceivedRewardDomain& From
        );



        class GS2RANKING2_API FCreateTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Ranking2::Domain::Model::FClusterRankingReceivedRewardDomain>,
            public TSharedFromThis<FCreateTask>
        {
            const TSharedPtr<FClusterRankingReceivedRewardDomain> Self;
            const Request::FCreateClusterRankingReceivedRewardByUserIdRequestPtr Request;
        public:
            explicit FCreateTask(
                const TSharedPtr<FClusterRankingReceivedRewardDomain>& Self,
                const Request::FCreateClusterRankingReceivedRewardByUserIdRequestPtr Request
            );

            FCreateTask(
                const FCreateTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Ranking2::Domain::Model::FClusterRankingReceivedRewardDomain>> Result
            ) override;
        };
        friend FCreateTask;

        TSharedPtr<FAsyncTask<FCreateTask>> Create(
            Request::FCreateClusterRankingReceivedRewardByUserIdRequestPtr Request
        );



        class GS2RANKING2_API FReceiveTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::FTransactionDomain>,
            public TSharedFromThis<FReceiveTask>
        {
            const TSharedPtr<FClusterRankingReceivedRewardDomain> Self;
            const Request::FReceiveClusterRankingReceivedRewardByUserIdRequestPtr Request;
        public:
            explicit FReceiveTask(
                const TSharedPtr<FClusterRankingReceivedRewardDomain>& Self,
                const Request::FReceiveClusterRankingReceivedRewardByUserIdRequestPtr Request
            );

            FReceiveTask(
                const FReceiveTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::FTransactionDomain>> Result
            ) override;
        };
        friend FReceiveTask;

        TSharedPtr<FAsyncTask<FReceiveTask>> Receive(
            Request::FReceiveClusterRankingReceivedRewardByUserIdRequestPtr Request
        );



        class GS2RANKING2_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Ranking2::Model::FClusterRankingReceivedReward>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FClusterRankingReceivedRewardDomain> Self;
            const Request::FGetClusterRankingReceivedRewardByUserIdRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FClusterRankingReceivedRewardDomain>& Self,
                const Request::FGetClusterRankingReceivedRewardByUserIdRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Ranking2::Model::FClusterRankingReceivedReward>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetClusterRankingReceivedRewardByUserIdRequestPtr Request
        );



        class GS2RANKING2_API FDeleteTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Ranking2::Domain::Model::FClusterRankingReceivedRewardDomain>,
            public TSharedFromThis<FDeleteTask>
        {
            const TSharedPtr<FClusterRankingReceivedRewardDomain> Self;
            const Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr Request;
        public:
            explicit FDeleteTask(
                const TSharedPtr<FClusterRankingReceivedRewardDomain>& Self,
                const Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr Request
            );

            FDeleteTask(
                const FDeleteTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Ranking2::Domain::Model::FClusterRankingReceivedRewardDomain>> Result
            ) override;
        };
        friend FDeleteTask;

        TSharedPtr<FAsyncTask<FDeleteTask>> Delete(
            Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr Request
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> RankingName,
            TOptional<FString> ClusterName,
            TOptional<int64> Season,
            TOptional<FString> UserId,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> ClusterName,
            TOptional<int64> Season,
            TOptional<FString> UserId
        );

        class GS2RANKING2_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Ranking2::Model::FClusterRankingReceivedReward>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FClusterRankingReceivedRewardDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FClusterRankingReceivedRewardDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Ranking2::Model::FClusterRankingReceivedReward>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::Ranking2::Model::FClusterRankingReceivedRewardPtr)> Callback
        );

        class GS2RANKING2_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FClusterRankingReceivedRewardDomain> Self;
            const TFunction<void(Gs2::Ranking2::Model::FClusterRankingReceivedRewardPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FClusterRankingReceivedRewardDomain>& Self,
                TFunction<void(Gs2::Ranking2::Model::FClusterRankingReceivedRewardPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::Ranking2::Model::FClusterRankingReceivedRewardPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FClusterRankingReceivedRewardDomain> FClusterRankingReceivedRewardDomainPtr;
}
