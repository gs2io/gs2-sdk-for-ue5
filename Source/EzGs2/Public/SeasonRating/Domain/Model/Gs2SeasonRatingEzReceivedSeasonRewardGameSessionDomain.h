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

#pragma once

#include "CoreMinimal.h"
#include "SeasonRating/Domain/Model/ReceivedSeasonRewardAccessToken.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzSeasonModel.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzTierModel.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzGameResult.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzBallot.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzSignedBallot.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzParticipation.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzReceivedSeasonReward.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzAcquireAction.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzConfig.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzVerifyActionResult.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzConsumeActionResult.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzAcquireActionResult.h"
#include "SeasonRating/Model/Gs2SeasonRatingEzTransactionResult.h"
#include "Gs2SeasonRatingEzReceivedSeasonRewardGameSessionDomain.h"
#include "SeasonRating/Domain/Iterator/Gs2SeasonRatingEzDescribeReceivedSeasonRewardsIterator.h"
#include "Core/EzTransactionGameSessionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::SeasonRating::Domain::Model
{

    class EZGS2_API FEzReceivedSeasonRewardGameSessionDomain final :
        public TSharedFromThis<FEzReceivedSeasonRewardGameSessionDomain>
    {
        Gs2::SeasonRating::Domain::Model::FReceivedSeasonRewardAccessTokenDomainPtr Domain;
        Gs2::UE5::Util::IGameSessionPtr GameSession;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzAcquireAction>>> AcquireActions() const;
        TOptional<FString> NamespaceName() const;
        TOptional<FString> UserId() const;
        TOptional<FString> SeasonName() const;

        FEzReceivedSeasonRewardGameSessionDomain(
            Gs2::SeasonRating::Domain::Model::FReceivedSeasonRewardAccessTokenDomainPtr Domain,
            Gs2::UE5::Util::IGameSessionPtr GameSession,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        class EZGS2_API FReceiveSeasonRewardTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>,
            public TSharedFromThis<FReceiveSeasonRewardTask>
        {
            TSharedPtr<FEzReceivedSeasonRewardGameSessionDomain> Self;
            TOptional<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzConfig>>> Config;

        public:
            explicit FReceiveSeasonRewardTask(
                TSharedPtr<FEzReceivedSeasonRewardGameSessionDomain> Self,
                TOptional<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzConfig>>> Config = TOptional<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzConfig>>>()
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>> Result
            ) override;
        };
        friend FReceiveSeasonRewardTask;

        TSharedPtr<FAsyncTask<FReceiveSeasonRewardTask>> ReceiveSeasonReward(
            TOptional<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzConfig>>> Config = TOptional<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzConfig>>>()
        );

        class EZGS2_API FModelTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonReward>,
            public TSharedFromThis<FModelTask>
        {
            TSharedPtr<FEzReceivedSeasonRewardGameSessionDomain> Self;

        public:
            explicit FModelTask(
                TSharedPtr<FEzReceivedSeasonRewardGameSessionDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonRewardPtr> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        Gs2::Core::Domain::CallbackID Subscribe(TFunction<void(Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonRewardPtr)> Callback);

        void Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId);

    };
    typedef TSharedPtr<FEzReceivedSeasonRewardGameSessionDomain> FEzReceivedSeasonRewardGameSessionDomainPtr;
}
