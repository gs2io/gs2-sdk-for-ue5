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

#include "GlobalCounter/Model/Gs2GlobalCounterEzContribution.h"

namespace Gs2::UE5::GlobalCounter::Model
{

    TSharedPtr<FEzContribution> FEzContribution::WithCounterName(
        const TOptional<FString> CounterName
    )
    {
        this->CounterNameValue = CounterName;
        return SharedThis(this);
    }

    TSharedPtr<FEzContribution> FEzContribution::WithUserId(
        const TOptional<FString> UserId
    )
    {
        this->UserIdValue = UserId;
        return SharedThis(this);
    }

    TSharedPtr<FEzContribution> FEzContribution::WithTargetId(
        const TOptional<FString> TargetId
    )
    {
        this->TargetIdValue = TargetId;
        return SharedThis(this);
    }

    TSharedPtr<FEzContribution> FEzContribution::WithSeason(
        const TOptional<int64> Season
    )
    {
        this->SeasonValue = Season;
        return SharedThis(this);
    }

    TSharedPtr<FEzContribution> FEzContribution::WithValue(
        const TOptional<int64> Value
    )
    {
        this->ValueValue = Value;
        return SharedThis(this);
    }
    TOptional<FString> FEzContribution::GetCounterName() const
    {
        return CounterNameValue;
    }
    TOptional<FString> FEzContribution::GetUserId() const
    {
        return UserIdValue;
    }
    TOptional<FString> FEzContribution::GetTargetId() const
    {
        return TargetIdValue;
    }
    TOptional<int64> FEzContribution::GetSeason() const
    {
        return SeasonValue;
    }

    FString FEzContribution::GetSeasonString() const
    {
        if (!SeasonValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), SeasonValue.GetValue());
    }
    TOptional<int64> FEzContribution::GetValue() const
    {
        return ValueValue;
    }

    FString FEzContribution::GetValueString() const
    {
        if (!ValueValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), ValueValue.GetValue());
    }

    Gs2::GlobalCounter::Model::FContributionPtr FEzContribution::ToModel() const
    {
        return MakeShared<Gs2::GlobalCounter::Model::FContribution>()
            ->WithCounterName(CounterNameValue)
            ->WithUserId(UserIdValue)
            ->WithTargetId(TargetIdValue)
            ->WithSeason(SeasonValue)
            ->WithValue(ValueValue);
    }

    TSharedPtr<FEzContribution> FEzContribution::FromModel(const Gs2::GlobalCounter::Model::FContributionPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzContribution>()
            ->WithCounterName(Model->GetCounterName())
            ->WithUserId(Model->GetUserId())
            ->WithTargetId(Model->GetTargetId())
            ->WithSeason(Model->GetSeason())
            ->WithValue(Model->GetValue());
    }
}