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
#include "Ranking2/Domain/Iterator/DescribeNamespacesIterator.h"
#include "Ranking2/Domain/Iterator/DescribeIgnoreUsersIterator.h"
#include "Ranking2/Domain/Iterator/DescribeRankingResetsIterator.h"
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
    class FIgnoreUserDomain;
    class FIgnoreUserAccessTokenDomain;
    class FRankingResetDomain;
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

    class GS2RANKING2_API FSubscribeRankingSeasonDomain:
        public TSharedFromThis<FSubscribeRankingSeasonDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const Ranking2::Domain::FGs2Ranking2DomainPtr Service;
        const Gs2::Ranking2::FGs2Ranking2RestClientPtr Client;

        public:
        TOptional<FString> NextPageToken;
        TOptional<FString> GetNextPageToken() const
        {
            return NextPageToken;
        }
        TOptional<FString> NamespaceName;
        TOptional<FString> RankingName;
        TOptional<int64> Season;
        TOptional<FString> UserId;
    private:

        FString ParentKey;

    public:

        FSubscribeRankingSeasonDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Ranking2::Domain::FGs2Ranking2DomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> RankingName,
            const TOptional<int64> Season,
            const TOptional<FString> UserId
            // ReSharper disable once CppMemberInitializersOrder
        );

        FSubscribeRankingSeasonDomain(
            const FSubscribeRankingSeasonDomain& From
        );



        class GS2RANKING2_API FPutSubscribeRankingScoreTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Ranking2::Domain::Model::FSubscribeRankingScoreDomain>,
            public TSharedFromThis<FPutSubscribeRankingScoreTask>
        {
            const TSharedPtr<FSubscribeRankingSeasonDomain> Self;
            const Request::FPutSubscribeRankingScoreByUserIdRequestPtr Request;
        public:
            explicit FPutSubscribeRankingScoreTask(
                const TSharedPtr<FSubscribeRankingSeasonDomain>& Self,
                const Request::FPutSubscribeRankingScoreByUserIdRequestPtr Request
            );

            FPutSubscribeRankingScoreTask(
                const FPutSubscribeRankingScoreTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Ranking2::Domain::Model::FSubscribeRankingScoreDomain>> Result
            ) override;
        };
        friend FPutSubscribeRankingScoreTask;

        TSharedPtr<FAsyncTask<FPutSubscribeRankingScoreTask>> PutSubscribeRankingScore(
            Request::FPutSubscribeRankingScoreByUserIdRequestPtr Request
        );

        Gs2::Ranking2::Domain::Iterator::FDescribeSubscribeRankingScoresByUserIdIteratorPtr SubscribeRankingScores(
            const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeSubscribeRankingScores(
            TFunction<void()> Callback
        );

        class FCollectSubscribeRankingScoresTask;

        Gs2::Core::Domain::CallbackID SubscribeSubscribeRankingScores(
            TFunction<void(TArray<Gs2::Ranking2::Model::FSubscribeRankingScorePtr>)> Callback,const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );

        void InvalidateSubscribeRankingScores(const TOptional<FString> TimeOffsetToken = TOptional<FString>());

        class GS2RANKING2_API FSubscribeSubscribeRankingScoresWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeSubscribeRankingScoresWithInitialCallTask>
        {
            const TSharedPtr<FSubscribeRankingSeasonDomain> Self;
            const TFunction<void(TArray<Gs2::Ranking2::Model::FSubscribeRankingScorePtr>)> Callback;
        const TOptional<FString> QueryTimeOffsetToken;
        public:
            FSubscribeSubscribeRankingScoresWithInitialCallTask(const TSharedPtr<FSubscribeRankingSeasonDomain>& Self, TFunction<void(TArray<Gs2::Ranking2::Model::FSubscribeRankingScorePtr>)> Callback,const TOptional<FString> TimeOffsetToken);
            FSubscribeSubscribeRankingScoresWithInitialCallTask(const FSubscribeSubscribeRankingScoresWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeSubscribeRankingScoresWithInitialCallTask>> SubscribeSubscribeRankingScoresWithInitialCall(
            TFunction<void(TArray<Gs2::Ranking2::Model::FSubscribeRankingScorePtr>)> Callback,const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );
        void UnsubscribeSubscribeRankingScores(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::Ranking2::Domain::Model::FSubscribeRankingScoreDomain> SubscribeRankingScore(
        );

        Gs2::Ranking2::Domain::Iterator::FDescribeSubscribeRankingsByUserIdIteratorPtr SubscribeRankings(
            const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeSubscribeRankings(
            TFunction<void()> Callback
        );

        class FCollectSubscribeRankingsTask;

        Gs2::Core::Domain::CallbackID SubscribeSubscribeRankings(
            TFunction<void(TArray<Gs2::Ranking2::Model::FSubscribeRankingDataPtr>)> Callback,const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );

        void InvalidateSubscribeRankings(const TOptional<FString> TimeOffsetToken = TOptional<FString>());

        class GS2RANKING2_API FSubscribeSubscribeRankingsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeSubscribeRankingsWithInitialCallTask>
        {
            const TSharedPtr<FSubscribeRankingSeasonDomain> Self;
            const TFunction<void(TArray<Gs2::Ranking2::Model::FSubscribeRankingDataPtr>)> Callback;
        const TOptional<FString> QueryTimeOffsetToken;
        public:
            FSubscribeSubscribeRankingsWithInitialCallTask(const TSharedPtr<FSubscribeRankingSeasonDomain>& Self, TFunction<void(TArray<Gs2::Ranking2::Model::FSubscribeRankingDataPtr>)> Callback,const TOptional<FString> TimeOffsetToken);
            FSubscribeSubscribeRankingsWithInitialCallTask(const FSubscribeSubscribeRankingsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeSubscribeRankingsWithInitialCallTask>> SubscribeSubscribeRankingsWithInitialCall(
            TFunction<void(TArray<Gs2::Ranking2::Model::FSubscribeRankingDataPtr>)> Callback,const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );
        void UnsubscribeSubscribeRankings(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::Ranking2::Domain::Model::FSubscribeRankingDataDomain> SubscribeRankingData(
            const FString ScorerUserId
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> RankingName,
            TOptional<int64> Season,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<int64> Season
        );

    };

    typedef TSharedPtr<FSubscribeRankingSeasonDomain> FSubscribeRankingSeasonDomainPtr;
}
