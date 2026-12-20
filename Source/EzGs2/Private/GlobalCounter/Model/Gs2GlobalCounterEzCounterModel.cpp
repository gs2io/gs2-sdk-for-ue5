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

#include "GlobalCounter/Model/Gs2GlobalCounterEzCounterModel.h"

namespace Gs2::UE5::GlobalCounter::Model
{

    TSharedPtr<FEzCounterModel> FEzCounterModel::WithCounterModelId(
        const TOptional<FString> CounterModelId
    )
    {
        this->CounterModelIdValue = CounterModelId;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounterModel> FEzCounterModel::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounterModel> FEzCounterModel::WithMetadata(
        const TOptional<FString> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounterModel> FEzCounterModel::WithPerUserLimit(
        const TOptional<int64> PerUserLimit
    )
    {
        this->PerUserLimitValue = PerUserLimit;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounterModel> FEzCounterModel::WithScheduleEventId(
        const TOptional<FString> ScheduleEventId
    )
    {
        this->ScheduleEventIdValue = ScheduleEventId;
        return SharedThis(this);
    }

    TSharedPtr<FEzCounterModel> FEzCounterModel::WithRewards(
        const TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzCounterReward>>> Rewards
    )
    {
        this->RewardsValue = Rewards;
        return SharedThis(this);
    }
    TOptional<FString> FEzCounterModel::GetCounterModelId() const
    {
        return CounterModelIdValue;
    }
    TOptional<FString> FEzCounterModel::GetName() const
    {
        return NameValue;
    }
    TOptional<FString> FEzCounterModel::GetMetadata() const
    {
        return MetadataValue;
    }
    TOptional<int64> FEzCounterModel::GetPerUserLimit() const
    {
        return PerUserLimitValue;
    }

    FString FEzCounterModel::GetPerUserLimitString() const
    {
        if (!PerUserLimitValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), PerUserLimitValue.GetValue());
    }
    TOptional<FString> FEzCounterModel::GetScheduleEventId() const
    {
        return ScheduleEventIdValue;
    }
    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzCounterReward>>> FEzCounterModel::GetRewards() const
    {
        return RewardsValue;
    }

    Gs2::GlobalCounter::Model::FCounterModelPtr FEzCounterModel::ToModel() const
    {
        return MakeShared<Gs2::GlobalCounter::Model::FCounterModel>()
            ->WithCounterModelId(CounterModelIdValue)
            ->WithName(NameValue)
            ->WithMetadata(MetadataValue)
            ->WithPerUserLimit(PerUserLimitValue)
            ->WithScheduleEventId(ScheduleEventIdValue)
            ->WithRewards([&]
                {
                    auto v = MakeShared<TArray<TSharedPtr<Gs2::GlobalCounter::Model::FCounterReward>>>();
                    if (RewardsValue == nullptr)
                    {
                        return v;
                    }
                    for (auto v2 : *RewardsValue)
                    {
                        v->Add(v2->ToModel());
                    }
                    return v;
                }()
            );
    }

    TSharedPtr<FEzCounterModel> FEzCounterModel::FromModel(const Gs2::GlobalCounter::Model::FCounterModelPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzCounterModel>()
            ->WithCounterModelId(Model->GetCounterModelId())
            ->WithName(Model->GetName())
            ->WithMetadata(Model->GetMetadata())
            ->WithPerUserLimit(Model->GetPerUserLimit())
            ->WithScheduleEventId(Model->GetScheduleEventId())
            ->WithRewards([&]
                {
                    auto v = MakeShared<TArray<TSharedPtr<FEzCounterReward>>>();
                    if (Model->GetRewards() == nullptr)
                    {
                        return v;
                    }
                    for (auto v2 : *Model->GetRewards())
                    {
                        v->Add(FEzCounterReward::FromModel(v2));
                    }
                    return v;
                }()
            );
    }
}