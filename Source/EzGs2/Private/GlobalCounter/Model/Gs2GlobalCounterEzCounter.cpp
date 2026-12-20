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

#include "GlobalCounter/Model/Gs2GlobalCounterEzCounter.h"

namespace Gs2::UE5::GlobalCounter::Model
{

    TSharedPtr<FEzCounter> FEzCounter::WithCounterId(
        const TOptional<FString> CounterId
    )
    {
        this->CounterIdValue = CounterId;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounter> FEzCounter::WithCounterName(
        const TOptional<FString> CounterName
    )
    {
        this->CounterNameValue = CounterName;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounter> FEzCounter::WithTargetId(
        const TOptional<FString> TargetId
    )
    {
        this->TargetIdValue = TargetId;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounter> FEzCounter::WithSeason(
        const TOptional<int64> Season
    )
    {
        this->SeasonValue = Season;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounter> FEzCounter::WithValue(
        const TOptional<int64> Value
    )
    {
        this->ValueValue = Value;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounter> FEzCounter::WithUpdatedAt(
        const TOptional<int64> UpdatedAt
    )
    {
        this->UpdatedAtValue = UpdatedAt;
        return SharedThis(this);
    }
    TOptional<FString> FEzCounter::GetCounterId() const
    {
        return CounterIdValue;
    }
    TOptional<FString> FEzCounter::GetCounterName() const
    {
        return CounterNameValue;
    }
    TOptional<FString> FEzCounter::GetTargetId() const
    {
        return TargetIdValue;
    }
    TOptional<int64> FEzCounter::GetSeason() const
    {
        return SeasonValue;
    }

    FString FEzCounter::GetSeasonString() const
    {
        if (!SeasonValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), SeasonValue.GetValue());
    }
    TOptional<int64> FEzCounter::GetValue() const
    {
        return ValueValue;
    }

    FString FEzCounter::GetValueString() const
    {
        if (!ValueValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), ValueValue.GetValue());
    }
    TOptional<int64> FEzCounter::GetUpdatedAt() const
    {
        return UpdatedAtValue;
    }

    FString FEzCounter::GetUpdatedAtString() const
    {
        if (!UpdatedAtValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), UpdatedAtValue.GetValue());
    }

    Gs2::GlobalCounter::Model::FCounterPtr FEzCounter::ToModel() const
    {
        return MakeShared<Gs2::GlobalCounter::Model::FCounter>()
            ->WithCounterId(CounterIdValue)
            ->WithCounterName(CounterNameValue)
            ->WithTargetId(TargetIdValue)
            ->WithSeason(SeasonValue)
            ->WithValue(ValueValue)
            ->WithUpdatedAt(UpdatedAtValue);
    }

    TSharedPtr<FEzCounter> FEzCounter::FromModel(const Gs2::GlobalCounter::Model::FCounterPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzCounter>()
            ->WithCounterId(Model->GetCounterId())
            ->WithCounterName(Model->GetCounterName())
            ->WithTargetId(Model->GetTargetId())
            ->WithSeason(Model->GetSeason())
            ->WithValue(Model->GetValue())
            ->WithUpdatedAt(Model->GetUpdatedAt());
    }
}