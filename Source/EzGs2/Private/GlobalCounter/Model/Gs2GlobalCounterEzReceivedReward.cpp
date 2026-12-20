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

#include "GlobalCounter/Model/Gs2GlobalCounterEzReceivedReward.h"

namespace Gs2::UE5::GlobalCounter::Model
{

    TSharedPtr<FEzReceivedReward> FEzReceivedReward::WithCounterName(
        const TOptional<FString> CounterName
    )
    {
        this->CounterNameValue = CounterName;
        return SharedThis(this);
    }

    TSharedPtr<FEzReceivedReward> FEzReceivedReward::WithUserId(
        const TOptional<FString> UserId
    )
    {
        this->UserIdValue = UserId;
        return SharedThis(this);
    }

    TSharedPtr<FEzReceivedReward> FEzReceivedReward::WithTargetId(
        const TOptional<FString> TargetId
    )
    {
        this->TargetIdValue = TargetId;
        return SharedThis(this);
    }

    TSharedPtr<FEzReceivedReward> FEzReceivedReward::WithSeason(
        const TOptional<int64> Season
    )
    {
        this->SeasonValue = Season;
        return SharedThis(this);
    }

    TSharedPtr<FEzReceivedReward> FEzReceivedReward::WithReceivedThresholds(
        const TSharedPtr<TArray<int64>> ReceivedThresholds
    )
    {
        this->ReceivedThresholdsValue = ReceivedThresholds;
        return SharedThis(this);
    }
    TOptional<FString> FEzReceivedReward::GetCounterName() const
    {
        return CounterNameValue;
    }
    TOptional<FString> FEzReceivedReward::GetUserId() const
    {
        return UserIdValue;
    }
    TOptional<FString> FEzReceivedReward::GetTargetId() const
    {
        return TargetIdValue;
    }
    TOptional<int64> FEzReceivedReward::GetSeason() const
    {
        return SeasonValue;
    }

    FString FEzReceivedReward::GetSeasonString() const
    {
        if (!SeasonValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), SeasonValue.GetValue());
    }
    TSharedPtr<TArray<int64>> FEzReceivedReward::GetReceivedThresholds() const
    {
        return ReceivedThresholdsValue;
    }

    Gs2::GlobalCounter::Model::FReceivedRewardPtr FEzReceivedReward::ToModel() const
    {
        return MakeShared<Gs2::GlobalCounter::Model::FReceivedReward>()
            ->WithCounterName(CounterNameValue)
            ->WithUserId(UserIdValue)
            ->WithTargetId(TargetIdValue)
            ->WithSeason(SeasonValue)
            ->WithReceivedThresholds(ReceivedThresholdsValue);
    }

    TSharedPtr<FEzReceivedReward> FEzReceivedReward::FromModel(const Gs2::GlobalCounter::Model::FReceivedRewardPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzReceivedReward>()
            ->WithCounterName(Model->GetCounterName())
            ->WithUserId(Model->GetUserId())
            ->WithTargetId(Model->GetTargetId())
            ->WithSeason(Model->GetSeason())
            ->WithReceivedThresholds(Model->GetReceivedThresholds());
    }
}