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

#include "GlobalCounter/Model/Gs2GlobalCounterEzCounterReward.h"

namespace Gs2::UE5::GlobalCounter::Model
{

    TSharedPtr<FEzCounterReward> FEzCounterReward::WithThreshold(
        const TOptional<int64> Threshold
    )
    {
        this->ThresholdValue = Threshold;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounterReward> FEzCounterReward::WithAcquireActions(
        const TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> AcquireActions
    )
    {
        this->AcquireActionsValue = AcquireActions;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounterReward> FEzCounterReward::WithMinimumContribution(
        const TOptional<int64> MinimumContribution
    )
    {
        this->MinimumContributionValue = MinimumContribution;
        return SharedThis(this);
    }
    TOptional<int64> FEzCounterReward::GetThreshold() const
    {
        return ThresholdValue;
    }

    FString FEzCounterReward::GetThresholdString() const
    {
        if (!ThresholdValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), ThresholdValue.GetValue());
    }
    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> FEzCounterReward::GetAcquireActions() const
    {
        return AcquireActionsValue;
    }
    TOptional<int64> FEzCounterReward::GetMinimumContribution() const
    {
        return MinimumContributionValue;
    }

    FString FEzCounterReward::GetMinimumContributionString() const
    {
        if (!MinimumContributionValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), MinimumContributionValue.GetValue());
    }

    Gs2::GlobalCounter::Model::FCounterRewardPtr FEzCounterReward::ToModel() const
    {
        return MakeShared<Gs2::GlobalCounter::Model::FCounterReward>()
            ->WithThreshold(ThresholdValue)
            ->WithAcquireActions([&]
                {
                    auto v = MakeShared<TArray<TSharedPtr<Gs2::GlobalCounter::Model::FAcquireAction>>>();
                    if (AcquireActionsValue == nullptr)
                    {
                        return v;
                    }
                    for (auto v2 : *AcquireActionsValue)
                    {
                        v->Add(v2->ToModel());
                    }
                    return v;
                }()
            )
            ->WithMinimumContribution(MinimumContributionValue);
    }

    TSharedPtr<FEzCounterReward> FEzCounterReward::FromModel(const Gs2::GlobalCounter::Model::FCounterRewardPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzCounterReward>()
            ->WithThreshold(Model->GetThreshold())
            ->WithAcquireActions([&]
                {
                    auto v = MakeShared<TArray<TSharedPtr<FEzAcquireAction>>>();
                    if (Model->GetAcquireActions() == nullptr)
                    {
                        return v;
                    }
                    for (auto v2 : *Model->GetAcquireActions())
                    {
                        v->Add(FEzAcquireAction::FromModel(v2));
                    }
                    return v;
                }()
            )
            ->WithMinimumContribution(Model->GetMinimumContribution());
    }
}