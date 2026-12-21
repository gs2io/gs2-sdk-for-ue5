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

#include "SeasonRating/Model/Gs2SeasonRatingEzReceivedSeasonReward.h"

namespace Gs2::UE5::SeasonRating::Model
{

    TSharedPtr<FEzReceivedSeasonReward> FEzReceivedSeasonReward::WithSeasonName(
        const TOptional<FString> SeasonName
    )
    {
        this->SeasonNameValue = SeasonName;
        return SharedThis(this);
    }

    TSharedPtr<FEzReceivedSeasonReward> FEzReceivedSeasonReward::WithUserId(
        const TOptional<FString> UserId
    )
    {
        this->UserIdValue = UserId;
        return SharedThis(this);
    }

    TSharedPtr<FEzReceivedSeasonReward> FEzReceivedSeasonReward::WithReceivedAt(
        const TOptional<int64> ReceivedAt
    )
    {
        this->ReceivedAtValue = ReceivedAt;
        return SharedThis(this);
    }
    TOptional<FString> FEzReceivedSeasonReward::GetSeasonName() const
    {
        return SeasonNameValue;
    }
    TOptional<FString> FEzReceivedSeasonReward::GetUserId() const
    {
        return UserIdValue;
    }
    TOptional<int64> FEzReceivedSeasonReward::GetReceivedAt() const
    {
        return ReceivedAtValue;
    }

    FString FEzReceivedSeasonReward::GetReceivedAtString() const
    {
        if (!ReceivedAtValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), ReceivedAtValue.GetValue());
    }

    Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr FEzReceivedSeasonReward::ToModel() const
    {
        return MakeShared<Gs2::SeasonRating::Model::FReceivedSeasonReward>()
            ->WithSeasonName(SeasonNameValue)
            ->WithUserId(UserIdValue)
            ->WithReceivedAt(ReceivedAtValue);
    }

    TSharedPtr<FEzReceivedSeasonReward> FEzReceivedSeasonReward::FromModel(const Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzReceivedSeasonReward>()
            ->WithSeasonName(Model->GetSeasonName())
            ->WithUserId(Model->GetUserId())
            ->WithReceivedAt(Model->GetReceivedAt());
    }
}