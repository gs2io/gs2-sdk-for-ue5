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
#include "SeasonRating/Domain/Model/Gs2SeasonRatingEzReceivedSeasonRewardGameSessionDomain.h"
#include "Core/BpGs2Constant.h"
#include "Gs2SeasonRatingReceivedSeasonReward.generated.h"

USTRUCT(BlueprintType)
struct FGs2SeasonRatingOwnReceivedSeasonReward
{
    GENERATED_BODY()

    Gs2::UE5::SeasonRating::Domain::Model::FEzReceivedSeasonRewardGameSessionDomainPtr Value = nullptr;
};

USTRUCT(BlueprintType)
struct FGs2SeasonRatingReceivedSeasonRewardValue
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString SeasonName = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString UserId = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 ReceivedAt = 0;
};

inline FGs2SeasonRatingReceivedSeasonRewardValue EzReceivedSeasonRewardToFGs2SeasonRatingReceivedSeasonRewardValue(
    const Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonRewardPtr Model
)
{
    FGs2SeasonRatingReceivedSeasonRewardValue Value;
    if (Model == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2SeasonRatingReceivedSeasonRewardFunctionLibrary::EzReceivedSeasonRewardToFGs2SeasonRatingReceivedSeasonRewardValue] Model parameter specification is missing."))
        return Value;
    }
    Value.SeasonName = Model->GetSeasonName() ? *Model->GetSeasonName() : "";
    Value.UserId = Model->GetUserId() ? *Model->GetUserId() : "";
    Value.ReceivedAt = Model->GetReceivedAt() ? *Model->GetReceivedAt() : 0;
    return Value;
}

inline Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonRewardPtr FGs2SeasonRatingReceivedSeasonRewardValueToEzReceivedSeasonReward(
    const FGs2SeasonRatingReceivedSeasonRewardValue Model
)
{
    return MakeShared<Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonReward>()
        ->WithSeasonName(Model.SeasonName)
        ->WithUserId(Model.UserId)
        ->WithReceivedAt(Model.ReceivedAt);
}

UCLASS()
class BPGS2_API UGs2SeasonRatingReceivedSeasonRewardFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
};