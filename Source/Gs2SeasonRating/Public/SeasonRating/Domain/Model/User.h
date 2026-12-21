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
#include "SeasonRating/Domain/Iterator/DescribeNamespacesIterator.h"
#include "SeasonRating/Domain/Iterator/DescribeMatchSessionsIterator.h"
#include "SeasonRating/Domain/Iterator/DescribeSeasonModelMastersIterator.h"
#include "SeasonRating/Domain/Iterator/DescribeSeasonModelsIterator.h"
#include "SeasonRating/Domain/Iterator/DescribeParticipationsIterator.h"
#include "SeasonRating/Domain/Iterator/DescribeParticipationsByUserIdIterator.h"
#include "SeasonRating/Domain/Iterator/DescribeReceivedSeasonRewardsIterator.h"
#include "SeasonRating/Domain/Iterator/DescribeReceivedSeasonRewardsByUserIdIterator.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::SeasonRating::Domain
{
    class FGs2SeasonRatingDomain;
    typedef TSharedPtr<FGs2SeasonRatingDomain> FGs2SeasonRatingDomainPtr;
}

namespace Gs2::SeasonRating::Domain::Model
{
    class FNamespaceDomain;
    class FMatchSessionDomain;
    class FSeasonModelMasterDomain;
    class FSeasonModelDomain;
    class FCurrentSeasonModelMasterDomain;
    class FBallotDomain;
    class FBallotAccessTokenDomain;
    class FVoteDomain;
    class FUserDomain;
    class FUserAccessTokenDomain;
    class FParticipationDomain;
    class FParticipationAccessTokenDomain;
    class FReceivedSeasonRewardDomain;
    class FReceivedSeasonRewardAccessTokenDomain;

    class GS2SEASONRATING_API FUserDomain:
        public TSharedFromThis<FUserDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const SeasonRating::Domain::FGs2SeasonRatingDomainPtr Service;
        const Gs2::SeasonRating::FGs2SeasonRatingRestClientPtr Client;

        public:
        TOptional<FString> NextPageToken;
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
            const SeasonRating::Domain::FGs2SeasonRatingDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> UserId
            // ReSharper disable once CppMemberInitializersOrder
        );

        FUserDomain(
            const FUserDomain& From
        );

        TSharedPtr<Gs2::SeasonRating::Domain::Model::FBallotDomain> Ballot(
            const FString SeasonName,
            const FString SessionName,
            const int32 NumberOfPlayer,
            const FString KeyId
        );

        Gs2::SeasonRating::Domain::Iterator::FDescribeParticipationsByUserIdIteratorPtr Participations(
            const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeParticipations(
            TFunction<void()> Callback
        );

        class FCollectParticipationsTask;

        Gs2::Core::Domain::CallbackID SubscribeParticipations(
            TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)> Callback,const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );

        void InvalidateParticipations(const TOptional<FString> TimeOffsetToken = TOptional<FString>());

        class GS2SEASONRATING_API FSubscribeParticipationsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeParticipationsWithInitialCallTask>
        {
            const TSharedPtr<FUserDomain> Self;
            const TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)> Callback;
        const TOptional<FString> QueryTimeOffsetToken;
        public:
            FSubscribeParticipationsWithInitialCallTask(const TSharedPtr<FUserDomain>& Self, TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)> Callback,const TOptional<FString> TimeOffsetToken);
            FSubscribeParticipationsWithInitialCallTask(const FSubscribeParticipationsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeParticipationsWithInitialCallTask>> SubscribeParticipationsWithInitialCall(
            TFunction<void(TArray<Gs2::SeasonRating::Model::FParticipationPtr>)> Callback,const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );
        void UnsubscribeParticipations(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::SeasonRating::Domain::Model::FParticipationDomain> Participation(
            const FString SeasonName
        );

        Gs2::SeasonRating::Domain::Iterator::FDescribeReceivedSeasonRewardsByUserIdIteratorPtr ReceivedSeasonRewards(
            const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeReceivedSeasonRewards(
            TFunction<void()> Callback
        );

        class FCollectReceivedSeasonRewardsTask;

        Gs2::Core::Domain::CallbackID SubscribeReceivedSeasonRewards(
            TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)> Callback,const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );

        void InvalidateReceivedSeasonRewards(const TOptional<FString> TimeOffsetToken = TOptional<FString>());

        class GS2SEASONRATING_API FSubscribeReceivedSeasonRewardsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeReceivedSeasonRewardsWithInitialCallTask>
        {
            const TSharedPtr<FUserDomain> Self;
            const TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)> Callback;
        const TOptional<FString> QueryTimeOffsetToken;
        public:
            FSubscribeReceivedSeasonRewardsWithInitialCallTask(const TSharedPtr<FUserDomain>& Self, TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)> Callback,const TOptional<FString> TimeOffsetToken);
            FSubscribeReceivedSeasonRewardsWithInitialCallTask(const FSubscribeReceivedSeasonRewardsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeReceivedSeasonRewardsWithInitialCallTask>> SubscribeReceivedSeasonRewardsWithInitialCall(
            TFunction<void(TArray<Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr>)> Callback,const TOptional<FString> TimeOffsetToken = TOptional<FString>()
        );
        void UnsubscribeReceivedSeasonRewards(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::SeasonRating::Domain::Model::FReceivedSeasonRewardDomain> ReceivedSeasonReward(
            const FString SeasonName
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
