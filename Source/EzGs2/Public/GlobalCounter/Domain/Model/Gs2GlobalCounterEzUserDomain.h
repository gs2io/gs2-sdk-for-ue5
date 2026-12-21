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
#include "GlobalCounter/Domain/Model/User.h"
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
#include "Gs2GlobalCounterEzContributionDomain.h"
#include "Gs2GlobalCounterEzReceivedRewardDomain.h"
#include "Gs2GlobalCounterEzUserDomain.h"
#include "Gs2GlobalCounterEzUserDomain.h"
#include "Gs2GlobalCounterEzUserGameSessionDomain.h"
#include "Core/EzTransactionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::GlobalCounter::Domain::Model
{

    class EZGS2_API FEzUserDomain final :
        public TSharedFromThis<FEzUserDomain>
    {
        Gs2::GlobalCounter::Domain::Model::FUserDomainPtr Domain;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> AcquireActions() const;
        TOptional<FString> NextPageToken() const;
        TOptional<FString> NamespaceName() const;
        TOptional<FString> UserId() const;

        FEzUserDomain(
            Gs2::GlobalCounter::Domain::Model::FUserDomainPtr Domain,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        Gs2::UE5::GlobalCounter::Domain::Model::FEzContributionDomainPtr Contribution(
            const FString CounterName,
            const FString TargetId,
            const int64 Season
        ) const;

        Gs2::UE5::GlobalCounter::Domain::Model::FEzReceivedRewardDomainPtr ReceivedReward(
            const FString CounterName,
            const FString TargetId,
            const int64 Season
        ) const;

    };
    typedef TSharedPtr<FEzUserDomain> FEzUserDomainPtr;
}
