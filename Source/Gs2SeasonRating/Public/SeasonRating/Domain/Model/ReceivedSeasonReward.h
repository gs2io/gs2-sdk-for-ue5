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

    class GS2SEASONRATING_API FReceivedSeasonRewardDomain:
        public TSharedFromThis<FReceivedSeasonRewardDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const SeasonRating::Domain::FGs2SeasonRatingDomainPtr Service;
        const Gs2::SeasonRating::FGs2SeasonRatingRestClientPtr Client;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::SeasonRating::Model::FAcquireAction>>> AcquireActions;
        TSharedPtr<TArray<TSharedPtr<Gs2::SeasonRating::Model::FAcquireAction>>> GetAcquireActions() const
        {
            return AcquireActions;
        }
        TOptional<FString> NamespaceName;
        TOptional<FString> UserId;
        TOptional<FString> SeasonName;
    private:

        FString ParentKey;

    public:

        FReceivedSeasonRewardDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const SeasonRating::Domain::FGs2SeasonRatingDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> UserId,
            const TOptional<FString> SeasonName
            // ReSharper disable once CppMemberInitializersOrder
        );

        FReceivedSeasonRewardDomain(
            const FReceivedSeasonRewardDomain& From
        );



        class GS2SEASONRATING_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::SeasonRating::Model::FReceivedSeasonReward>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FReceivedSeasonRewardDomain> Self;
            const Request::FGetReceivedSeasonRewardByUserIdRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FReceivedSeasonRewardDomain>& Self,
                const Request::FGetReceivedSeasonRewardByUserIdRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::SeasonRating::Model::FReceivedSeasonReward>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetReceivedSeasonRewardByUserIdRequestPtr Request
        );



        class GS2SEASONRATING_API FReceiveSeasonRewardTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::FTransactionDomain>,
            public TSharedFromThis<FReceiveSeasonRewardTask>
        {
            const TSharedPtr<FReceivedSeasonRewardDomain> Self;
            const Request::FReceiveSeasonRewardByUserIdRequestPtr Request;
        public:
            explicit FReceiveSeasonRewardTask(
                const TSharedPtr<FReceivedSeasonRewardDomain>& Self,
                const Request::FReceiveSeasonRewardByUserIdRequestPtr Request
            );

            FReceiveSeasonRewardTask(
                const FReceiveSeasonRewardTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::FTransactionDomain>> Result
            ) override;
        };
        friend FReceiveSeasonRewardTask;

        TSharedPtr<FAsyncTask<FReceiveSeasonRewardTask>> ReceiveSeasonReward(
            Request::FReceiveSeasonRewardByUserIdRequestPtr Request
        );



        class GS2SEASONRATING_API FMarkSeasonRewardReceivedTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::SeasonRating::Domain::Model::FReceivedSeasonRewardDomain>,
            public TSharedFromThis<FMarkSeasonRewardReceivedTask>
        {
            const TSharedPtr<FReceivedSeasonRewardDomain> Self;
            const Request::FMarkSeasonRewardReceivedByUserIdRequestPtr Request;
        public:
            explicit FMarkSeasonRewardReceivedTask(
                const TSharedPtr<FReceivedSeasonRewardDomain>& Self,
                const Request::FMarkSeasonRewardReceivedByUserIdRequestPtr Request
            );

            FMarkSeasonRewardReceivedTask(
                const FMarkSeasonRewardReceivedTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::SeasonRating::Domain::Model::FReceivedSeasonRewardDomain>> Result
            ) override;
        };
        friend FMarkSeasonRewardReceivedTask;

        TSharedPtr<FAsyncTask<FMarkSeasonRewardReceivedTask>> MarkSeasonRewardReceived(
            Request::FMarkSeasonRewardReceivedByUserIdRequestPtr Request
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
            public Gs2::Core::Util::TGs2Future<Gs2::SeasonRating::Model::FReceivedSeasonReward>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FReceivedSeasonRewardDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FReceivedSeasonRewardDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::SeasonRating::Model::FReceivedSeasonReward>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr)> Callback
        );

        class GS2SEASONRATING_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FReceivedSeasonRewardDomain> Self;
            const TFunction<void(Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FReceivedSeasonRewardDomain>& Self,
                TFunction<void(Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FReceivedSeasonRewardDomain> FReceivedSeasonRewardDomainPtr;
}
