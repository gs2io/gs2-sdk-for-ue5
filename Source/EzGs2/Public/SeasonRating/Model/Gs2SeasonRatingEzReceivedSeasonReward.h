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
#include "SeasonRating/Model/ReceivedSeasonReward.h"

namespace Gs2::UE5::SeasonRating::Model
{
	class EZGS2_API FEzReceivedSeasonReward final : public TSharedFromThis<FEzReceivedSeasonReward>
	{
        TOptional<FString> SeasonNameValue;
        TOptional<FString> UserIdValue;
        TOptional<int64> ReceivedAtValue;

	public:
        TSharedPtr<FEzReceivedSeasonReward> WithSeasonName(const TOptional<FString> SeasonName);
        TSharedPtr<FEzReceivedSeasonReward> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FEzReceivedSeasonReward> WithReceivedAt(const TOptional<int64> ReceivedAt);

        TOptional<FString> GetSeasonName() const;

        TOptional<FString> GetUserId() const;

        TOptional<int64> GetReceivedAt() const;
        FString GetReceivedAtString() const;

        Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr ToModel() const;
        static TSharedPtr<FEzReceivedSeasonReward> FromModel(Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr Model);
    };
    typedef TSharedPtr<FEzReceivedSeasonReward> FEzReceivedSeasonRewardPtr;
}