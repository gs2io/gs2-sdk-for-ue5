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

#include "SeasonRating/Model/Gs2SeasonRatingEzParticipation.h"

namespace Gs2::UE5::SeasonRating::Model
{

    TSharedPtr<FEzParticipation> FEzParticipation::WithSeasonName(
        const TOptional<FString> SeasonName
    )
    {
        this->SeasonNameValue = SeasonName;
        return SharedThis(this);
    }

    TSharedPtr<FEzParticipation> FEzParticipation::WithUserId(
        const TOptional<FString> UserId
    )
    {
        this->UserIdValue = UserId;
        return SharedThis(this);
    }

    TSharedPtr<FEzParticipation> FEzParticipation::WithCreatedAt(
        const TOptional<int64> CreatedAt
    )
    {
        this->CreatedAtValue = CreatedAt;
        return SharedThis(this);
    }
    TOptional<FString> FEzParticipation::GetSeasonName() const
    {
        return SeasonNameValue;
    }
    TOptional<FString> FEzParticipation::GetUserId() const
    {
        return UserIdValue;
    }
    TOptional<int64> FEzParticipation::GetCreatedAt() const
    {
        return CreatedAtValue;
    }

    FString FEzParticipation::GetCreatedAtString() const
    {
        if (!CreatedAtValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), CreatedAtValue.GetValue());
    }

    Gs2::SeasonRating::Model::FParticipationPtr FEzParticipation::ToModel() const
    {
        return MakeShared<Gs2::SeasonRating::Model::FParticipation>()
            ->WithSeasonName(SeasonNameValue)
            ->WithUserId(UserIdValue)
            ->WithCreatedAt(CreatedAtValue);
    }

    TSharedPtr<FEzParticipation> FEzParticipation::FromModel(const Gs2::SeasonRating::Model::FParticipationPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzParticipation>()
            ->WithSeasonName(Model->GetSeasonName())
            ->WithUserId(Model->GetUserId())
            ->WithCreatedAt(Model->GetCreatedAt());
    }
}