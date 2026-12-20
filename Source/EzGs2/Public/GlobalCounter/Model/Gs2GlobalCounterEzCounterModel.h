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
#include "GlobalCounter/Model/CounterModel.h"
#include "Gs2GlobalCounterEzCounterReward.h"

namespace Gs2::UE5::GlobalCounter::Model
{
	class EZGS2_API FEzCounterModel final : public TSharedFromThis<FEzCounterModel>
	{
        TOptional<FString> CounterModelIdValue;
        TOptional<FString> NameValue;
        TOptional<FString> MetadataValue;
        TOptional<int64> PerUserLimitValue;
        TOptional<FString> ScheduleEventIdValue;
        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzCounterReward>>> RewardsValue;

	public:
        TSharedPtr<FEzCounterModel> WithCounterModelId(const TOptional<FString> CounterModelId);
        TSharedPtr<FEzCounterModel> WithName(const TOptional<FString> Name);
        TSharedPtr<FEzCounterModel> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FEzCounterModel> WithPerUserLimit(const TOptional<int64> PerUserLimit);
        TSharedPtr<FEzCounterModel> WithScheduleEventId(const TOptional<FString> ScheduleEventId);
        TSharedPtr<FEzCounterModel> WithRewards(const TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzCounterReward>>> Rewards);

        TOptional<FString> GetCounterModelId() const;

        TOptional<FString> GetName() const;

        TOptional<FString> GetMetadata() const;

        TOptional<int64> GetPerUserLimit() const;
        FString GetPerUserLimitString() const;

        TOptional<FString> GetScheduleEventId() const;

        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzCounterReward>>> GetRewards() const;

        Gs2::GlobalCounter::Model::FCounterModelPtr ToModel() const;
        static TSharedPtr<FEzCounterModel> FromModel(Gs2::GlobalCounter::Model::FCounterModelPtr Model);
    };
    typedef TSharedPtr<FEzCounterModel> FEzCounterModelPtr;
}