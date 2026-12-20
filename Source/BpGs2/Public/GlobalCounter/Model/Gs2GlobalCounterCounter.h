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
#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzCounterDomain.h"
#include "Core/BpGs2Constant.h"
#include "Gs2GlobalCounterCounter.generated.h"

USTRUCT(BlueprintType)
struct FGs2GlobalCounterCounter
{
    GENERATED_BODY()

    Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterDomainPtr Value = nullptr;
};

USTRUCT(BlueprintType)
struct FGs2GlobalCounterCounterValue
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString CounterId = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString CounterName = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString TargetId = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 Season = 0;
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 Value = 0;
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 UpdatedAt = 0;
};

inline FGs2GlobalCounterCounterValue EzCounterToFGs2GlobalCounterCounterValue(
    const Gs2::UE5::GlobalCounter::Model::FEzCounterPtr Model
)
{
    FGs2GlobalCounterCounterValue Value;
    if (Model == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterCounterFunctionLibrary::EzCounterToFGs2GlobalCounterCounterValue] Model parameter specification is missing."))
        return Value;
    }
    Value.CounterId = Model->GetCounterId() ? *Model->GetCounterId() : "";
    Value.CounterName = Model->GetCounterName() ? *Model->GetCounterName() : "";
    Value.TargetId = Model->GetTargetId() ? *Model->GetTargetId() : "";
    Value.Season = Model->GetSeason() ? *Model->GetSeason() : 0;
    Value.Value = Model->GetValue() ? *Model->GetValue() : 0;
    Value.UpdatedAt = Model->GetUpdatedAt() ? *Model->GetUpdatedAt() : 0;
    return Value;
}

inline Gs2::UE5::GlobalCounter::Model::FEzCounterPtr FGs2GlobalCounterCounterValueToEzCounter(
    const FGs2GlobalCounterCounterValue Model
)
{
    return MakeShared<Gs2::UE5::GlobalCounter::Model::FEzCounter>()
        ->WithCounterId(Model.CounterId)
        ->WithCounterName(Model.CounterName)
        ->WithTargetId(Model.TargetId)
        ->WithSeason(Model.Season)
        ->WithValue(Model.Value)
        ->WithUpdatedAt(Model.UpdatedAt);
}

UCLASS()
class BPGS2_API UGs2GlobalCounterCounterFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
};