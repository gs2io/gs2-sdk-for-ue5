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
#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzContributionGameSessionDomain.h"
#include "Core/BpGs2Constant.h"
#include "Gs2GlobalCounterContribution.generated.h"

USTRUCT(BlueprintType)
struct FGs2GlobalCounterOwnContribution
{
    GENERATED_BODY()

    Gs2::UE5::GlobalCounter::Domain::Model::FEzContributionGameSessionDomainPtr Value = nullptr;
};

USTRUCT(BlueprintType)
struct FGs2GlobalCounterContributionValue
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString CounterName = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString UserId = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString TargetId = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 Season = 0;
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 Value = 0;
};

inline FGs2GlobalCounterContributionValue EzContributionToFGs2GlobalCounterContributionValue(
    const Gs2::UE5::GlobalCounter::Model::FEzContributionPtr Model
)
{
    FGs2GlobalCounterContributionValue Value;
    if (Model == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterContributionFunctionLibrary::EzContributionToFGs2GlobalCounterContributionValue] Model parameter specification is missing."))
        return Value;
    }
    Value.CounterName = Model->GetCounterName() ? *Model->GetCounterName() : "";
    Value.UserId = Model->GetUserId() ? *Model->GetUserId() : "";
    Value.TargetId = Model->GetTargetId() ? *Model->GetTargetId() : "";
    Value.Season = Model->GetSeason() ? *Model->GetSeason() : 0;
    Value.Value = Model->GetValue() ? *Model->GetValue() : 0;
    return Value;
}

inline Gs2::UE5::GlobalCounter::Model::FEzContributionPtr FGs2GlobalCounterContributionValueToEzContribution(
    const FGs2GlobalCounterContributionValue Model
)
{
    return MakeShared<Gs2::UE5::GlobalCounter::Model::FEzContribution>()
        ->WithCounterName(Model.CounterName)
        ->WithUserId(Model.UserId)
        ->WithTargetId(Model.TargetId)
        ->WithSeason(Model.Season)
        ->WithValue(Model.Value);
}

UCLASS()
class BPGS2_API UGs2GlobalCounterContributionFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
};