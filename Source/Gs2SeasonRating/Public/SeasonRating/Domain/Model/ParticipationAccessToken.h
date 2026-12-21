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
#include "SeasonRating/Gs2SeasonRating.h"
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

    class GS2SEASONRATING_API FParticipationAccessTokenDomain:
        public TSharedFromThis<FParticipationAccessTokenDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const SeasonRating::Domain::FGs2SeasonRatingDomainPtr Service;
        const Gs2::SeasonRating::FGs2SeasonRatingRestClientPtr Client;

        public:
        TOptional<FString> NamespaceName;
        Gs2::Auth::Model::FAccessTokenPtr AccessToken;
        TOptional<FString> UserId() const { return AccessToken->GetUserId(); }
        TOptional<FString> SeasonName;
    private:

        FString ParentKey;

    public:

        FParticipationAccessTokenDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const SeasonRating::Domain::FGs2SeasonRatingDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
            const TOptional<FString> SeasonName
            // ReSharper disable once CppMemberInitializersOrder
        );

        FParticipationAccessTokenDomain(
            const FParticipationAccessTokenDomain& From
        );



        class GS2SEASONRATING_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::SeasonRating::Model::FParticipation>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FParticipationAccessTokenDomain> Self;
            const Request::FGetParticipationRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FParticipationAccessTokenDomain>& Self,
                const Request::FGetParticipationRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::SeasonRating::Model::FParticipation>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetParticipationRequestPtr Request
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> UserId,
            TOptional<FString> SeasonName,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> SeasonName
        );

        class GS2SEASONRATING_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::SeasonRating::Model::FParticipation>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FParticipationAccessTokenDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FParticipationAccessTokenDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::SeasonRating::Model::FParticipation>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::SeasonRating::Model::FParticipationPtr)> Callback
        );

        class GS2SEASONRATING_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FParticipationAccessTokenDomain> Self;
            const TFunction<void(Gs2::SeasonRating::Model::FParticipationPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FParticipationAccessTokenDomain>& Self,
                TFunction<void(Gs2::SeasonRating::Model::FParticipationPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::SeasonRating::Model::FParticipationPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FParticipationAccessTokenDomain> FParticipationAccessTokenDomainPtr;
}
