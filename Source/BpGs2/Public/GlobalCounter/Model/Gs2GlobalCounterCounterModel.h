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
#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzCounterModelDomain.h"
#include "GlobalCounter/Model/Gs2GlobalCounterCounterReward.h"
#include "Core/BpGs2Constant.h"
#include "Gs2GlobalCounterCounterModel.generated.h"

USTRUCT(BlueprintType)
struct FGs2GlobalCounterCounterModel
{
    GENERATED_BODY()

    Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterModelDomainPtr Value = nullptr;
};

USTRUCT(BlueprintType)
struct FGs2GlobalCounterCounterModelValue
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString CounterModelId = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString Name = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString Metadata = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 PerUserLimit = 0;
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString ScheduleEventId = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    TArray<FGs2GlobalCounterCounterReward> Rewards = TArray<FGs2GlobalCounterCounterReward>();
};

inline FGs2GlobalCounterCounterModelValue EzCounterModelToFGs2GlobalCounterCounterModelValue(
    const Gs2::UE5::GlobalCounter::Model::FEzCounterModelPtr Model
)
{
    FGs2GlobalCounterCounterModelValue Value;
    if (Model == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterCounterModelFunctionLibrary::EzCounterModelToFGs2GlobalCounterCounterModelValue] Model parameter specification is missing."))
        return Value;
    }
    Value.CounterModelId = Model->GetCounterModelId() ? *Model->GetCounterModelId() : "";
    Value.Name = Model->GetName() ? *Model->GetName() : "";
    Value.Metadata = Model->GetMetadata() ? *Model->GetMetadata() : "";
    Value.PerUserLimit = Model->GetPerUserLimit() ? *Model->GetPerUserLimit() : 0;
    Value.ScheduleEventId = Model->GetScheduleEventId() ? *Model->GetScheduleEventId() : "";
    Value.Rewards = Model->GetRewards() ? [&]
    {
        TArray<FGs2GlobalCounterCounterReward> r;
        for (auto v : *Model->GetRewards())
        {
            r.Add(EzCounterRewardToFGs2GlobalCounterCounterReward(v));
        }
        return r;
    }() : TArray<FGs2GlobalCounterCounterReward>();
    return Value;
}

inline Gs2::UE5::GlobalCounter::Model::FEzCounterModelPtr FGs2GlobalCounterCounterModelValueToEzCounterModel(
    const FGs2GlobalCounterCounterModelValue Model
)
{
    return MakeShared<Gs2::UE5::GlobalCounter::Model::FEzCounterModel>()
        ->WithCounterModelId(Model.CounterModelId)
        ->WithName(Model.Name)
        ->WithMetadata(Model.Metadata)
        ->WithPerUserLimit(Model.PerUserLimit)
        ->WithScheduleEventId(Model.ScheduleEventId)
        ->WithRewards([&]{
            auto r = MakeShared<TArray<Gs2::UE5::GlobalCounter::Model::FEzCounterRewardPtr>>();
            for (auto v : Model.Rewards) {
                r->Add(FGs2GlobalCounterCounterRewardToEzCounterReward(v));
            }
            return r;
        }());
}

UCLASS()
class BPGS2_API UGs2GlobalCounterCounterModelFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
};