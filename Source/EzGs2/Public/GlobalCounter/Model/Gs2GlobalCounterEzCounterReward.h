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
#include "GlobalCounter/Model/CounterReward.h"
#include "Gs2GlobalCounterEzAcquireAction.h"

namespace Gs2::UE5::GlobalCounter::Model
{
	class EZGS2_API FEzCounterReward final : public TSharedFromThis<FEzCounterReward>
	{
        TOptional<int64> ThresholdValue;
        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> AcquireActionsValue;
        TOptional<int64> MinimumContributionValue;

	public:
        TSharedPtr<FEzCounterReward> WithThreshold(const TOptional<int64> Threshold);
        TSharedPtr<FEzCounterReward> WithAcquireActions(const TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> AcquireActions);
        TSharedPtr<FEzCounterReward> WithMinimumContribution(const TOptional<int64> MinimumContribution);

        TOptional<int64> GetThreshold() const;
        FString GetThresholdString() const;

        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> GetAcquireActions() const;

        TOptional<int64> GetMinimumContribution() const;
        FString GetMinimumContributionString() const;

        Gs2::GlobalCounter::Model::FCounterRewardPtr ToModel() const;
        static TSharedPtr<FEzCounterReward> FromModel(Gs2::GlobalCounter::Model::FCounterRewardPtr Model);
    };
    typedef TSharedPtr<FEzCounterReward> FEzCounterRewardPtr;
}