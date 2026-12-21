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
#include "SeasonRating/Domain/Model/Gs2SeasonRatingEzParticipationGameSessionDomain.h"
#include "Core/BpGs2Constant.h"
#include "Gs2SeasonRatingParticipation.generated.h"

USTRUCT(BlueprintType)
struct FGs2SeasonRatingOwnParticipation
{
    GENERATED_BODY()

    Gs2::UE5::SeasonRating::Domain::Model::FEzParticipationGameSessionDomainPtr Value = nullptr;
};

USTRUCT(BlueprintType)
struct FGs2SeasonRatingParticipationValue
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString SeasonName = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString UserId = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 CreatedAt = 0;
};

inline FGs2SeasonRatingParticipationValue EzParticipationToFGs2SeasonRatingParticipationValue(
    const Gs2::UE5::SeasonRating::Model::FEzParticipationPtr Model
)
{
    FGs2SeasonRatingParticipationValue Value;
    if (Model == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2SeasonRatingParticipationFunctionLibrary::EzParticipationToFGs2SeasonRatingParticipationValue] Model parameter specification is missing."))
        return Value;
    }
    Value.SeasonName = Model->GetSeasonName() ? *Model->GetSeasonName() : "";
    Value.UserId = Model->GetUserId() ? *Model->GetUserId() : "";
    Value.CreatedAt = Model->GetCreatedAt() ? *Model->GetCreatedAt() : 0;
    return Value;
}

inline Gs2::UE5::SeasonRating::Model::FEzParticipationPtr FGs2SeasonRatingParticipationValueToEzParticipation(
    const FGs2SeasonRatingParticipationValue Model
)
{
    return MakeShared<Gs2::UE5::SeasonRating::Model::FEzParticipation>()
        ->WithSeasonName(Model.SeasonName)
        ->WithUserId(Model.UserId)
        ->WithCreatedAt(Model.CreatedAt);
}

UCLASS()
class BPGS2_API UGs2SeasonRatingParticipationFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
};