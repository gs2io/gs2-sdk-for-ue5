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
#include "GlobalCounter/Domain/Model/UserAccessToken.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzCounter.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzContribution.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzReceivedReward.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzCounterModel.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzCounterReward.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzAcquireAction.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzConfig.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzVerifyActionResult.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzConsumeActionResult.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzAcquireActionResult.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzTransactionResult.h"
#include "Gs2GlobalCounterEzContributionGameSessionDomain.h"
#include "GlobalCounter/Domain/Iterator/Gs2GlobalCounterEzDescribeContributionsIterator.h"
#include "Gs2GlobalCounterEzReceivedRewardGameSessionDomain.h"
#include "GlobalCounter/Domain/Iterator/Gs2GlobalCounterEzDescribeReceivedRewardsIterator.h"
#include "Gs2GlobalCounterEzUserGameSessionDomain.h"
#include "Core/EzTransactionGameSessionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::GlobalCounter::Domain::Model
{

    class EZGS2_API FEzUserGameSessionDomain final :
        public TSharedFromThis<FEzUserGameSessionDomain>
    {
        Gs2::GlobalCounter::Domain::Model::FUserAccessTokenDomainPtr Domain;
        Gs2::UE5::Util::IGameSessionPtr GameSession;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> AcquireActions() const;
        TOptional<FString> NextPageToken() const;
        TOptional<FString> NamespaceName() const;
        TOptional<FString> UserId() const;

        FEzUserGameSessionDomain(
            Gs2::GlobalCounter::Domain::Model::FUserAccessTokenDomainPtr Domain,
            Gs2::UE5::Util::IGameSessionPtr GameSession,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        class EZGS2_API FReceiveRewardTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>,
            public TSharedFromThis<FReceiveRewardTask>
        {
            TSharedPtr<FEzUserGameSessionDomain> Self;
            FString CounterName;
            int64 Threshold;
            TOptional<FString> TargetId;
            TOptional<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzConfig>>> Config;

        public:
            explicit FReceiveRewardTask(
                TSharedPtr<FEzUserGameSessionDomain> Self,
                FString CounterName,
                int64 Threshold,
                TOptional<FString> TargetId = TOptional<FString>(),
                TOptional<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzConfig>>> Config = TOptional<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzConfig>>>()
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>> Result
            ) override;
        };
        friend FReceiveRewardTask;

        TSharedPtr<FAsyncTask<FReceiveRewardTask>> ReceiveReward(
            FString CounterName,
            int64 Threshold,
            TOptional<FString> TargetId = TOptional<FString>(),
            TOptional<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzConfig>>> Config = TOptional<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzConfig>>>()
        );

        Gs2::UE5::GlobalCounter::Domain::Iterator::FEzDescribeContributionsIteratorPtr Contributions(
            const TOptional<FString> CounterName = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeContributions(TFunction<void()> Callback, const TOptional<FString> CounterName = TOptional<FString>());

        void UnsubscribeContributions(
                Gs2::Core::Domain::CallbackID CallbackId
                , const TOptional<FString> CounterName = TOptional<FString>());

        Gs2::UE5::GlobalCounter::Domain::Iterator::FEzDescribeReceivedRewardsIteratorPtr ReceivedRewards(
            const TOptional<FString> CounterName = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeReceivedRewards(TFunction<void()> Callback, const TOptional<FString> CounterName = TOptional<FString>());

        void UnsubscribeReceivedRewards(
                Gs2::Core::Domain::CallbackID CallbackId
                , const TOptional<FString> CounterName = TOptional<FString>());

        Gs2::UE5::GlobalCounter::Domain::Model::FEzContributionGameSessionDomainPtr Contribution(
            const FString CounterName,
            const FString TargetId,
            const int64 Season
        ) const;

        Gs2::UE5::GlobalCounter::Domain::Model::FEzReceivedRewardGameSessionDomainPtr ReceivedReward(
            const FString CounterName,
            const FString TargetId,
            const int64 Season
        ) const;

    };
    typedef TSharedPtr<FEzUserGameSessionDomain> FEzUserGameSessionDomainPtr;
}
