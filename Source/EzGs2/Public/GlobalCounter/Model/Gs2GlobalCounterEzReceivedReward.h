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
#include "GlobalCounter/Model/ReceivedReward.h"

namespace Gs2::UE5::GlobalCounter::Model
{
	class EZGS2_API FEzReceivedReward final : public TSharedFromThis<FEzReceivedReward>
	{
        TOptional<FString> CounterNameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> TargetIdValue;
        TOptional<int64> SeasonValue;
        TSharedPtr<TArray<int64>> ReceivedThresholdsValue;

	public:
        TSharedPtr<FEzReceivedReward> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FEzReceivedReward> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FEzReceivedReward> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FEzReceivedReward> WithSeason(const TOptional<int64> Season);
        TSharedPtr<FEzReceivedReward> WithReceivedThresholds(const TSharedPtr<TArray<int64>> ReceivedThresholds);

        TOptional<FString> GetCounterName() const;

        TOptional<FString> GetUserId() const;

        TOptional<FString> GetTargetId() const;

        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;

        TSharedPtr<TArray<int64>> GetReceivedThresholds() const;

        Gs2::GlobalCounter::Model::FReceivedRewardPtr ToModel() const;
        static TSharedPtr<FEzReceivedReward> FromModel(Gs2::GlobalCounter::Model::FReceivedRewardPtr Model);
    };
    typedef TSharedPtr<FEzReceivedReward> FEzReceivedRewardPtr;
}