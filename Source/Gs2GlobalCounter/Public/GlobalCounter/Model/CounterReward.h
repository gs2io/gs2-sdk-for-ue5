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
#include "Core/Gs2Object.h"
#include "AcquireAction.h"

namespace Gs2::GlobalCounter::Model
{
    class GS2GLOBALCOUNTER_API FCounterReward final : public FGs2Object, public TSharedFromThis<FCounterReward>
    {
        TOptional<int64> ThresholdValue;
        TSharedPtr<TArray<TSharedPtr<FAcquireAction>>> AcquireActionsValue;
        TOptional<int64> MinimumContributionValue;

    public:
        FCounterReward();
        FCounterReward(
            const FCounterReward& From
        );
        virtual ~FCounterReward() override = default;

        TSharedPtr<FCounterReward> WithThreshold(const TOptional<int64> Threshold);
        TSharedPtr<FCounterReward> WithAcquireActions(const TSharedPtr<TArray<TSharedPtr<FAcquireAction>>> AcquireActions);
        TSharedPtr<FCounterReward> WithMinimumContribution(const TOptional<int64> MinimumContribution);

        TOptional<int64> GetThreshold() const;
        FString GetThresholdString() const;
        TSharedPtr<TArray<TSharedPtr<FAcquireAction>>> GetAcquireActions() const;
        TOptional<int64> GetMinimumContribution() const;
        FString GetMinimumContributionString() const;


        static TSharedPtr<FCounterReward> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FCounterReward, ESPMode::ThreadSafe> FCounterRewardPtr;
}