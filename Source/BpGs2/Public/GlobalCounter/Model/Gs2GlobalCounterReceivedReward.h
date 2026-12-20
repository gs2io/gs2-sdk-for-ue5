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
#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzReceivedRewardGameSessionDomain.h"
#include "Core/BpGs2Constant.h"
#include "Gs2GlobalCounterReceivedReward.generated.h"

USTRUCT(BlueprintType)
struct FGs2GlobalCounterOwnReceivedReward
{
    GENERATED_BODY()

    Gs2::UE5::GlobalCounter::Domain::Model::FEzReceivedRewardGameSessionDomainPtr Value = nullptr;
};

USTRUCT(BlueprintType)
struct FGs2GlobalCounterReceivedRewardValue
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
    TArray<int64> ReceivedThresholds = TArray<int64>();
};

inline FGs2GlobalCounterReceivedRewardValue EzReceivedRewardToFGs2GlobalCounterReceivedRewardValue(
    const Gs2::UE5::GlobalCounter::Model::FEzReceivedRewardPtr Model
)
{
    FGs2GlobalCounterReceivedRewardValue Value;
    if (Model == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterReceivedRewardFunctionLibrary::EzReceivedRewardToFGs2GlobalCounterReceivedRewardValue] Model parameter specification is missing."))
        return Value;
    }
    Value.CounterName = Model->GetCounterName() ? *Model->GetCounterName() : "";
    Value.UserId = Model->GetUserId() ? *Model->GetUserId() : "";
    Value.TargetId = Model->GetTargetId() ? *Model->GetTargetId() : "";
    Value.Season = Model->GetSeason() ? *Model->GetSeason() : 0;
    Value.ReceivedThresholds = Model->GetReceivedThresholds() ? [&]
    {
        TArray<int64> r;
        for (auto v : *Model->GetReceivedThresholds())
        {
            r.Add(v);
        }
        return r;
    }() : TArray<int64>();
    return Value;
}

inline Gs2::UE5::GlobalCounter::Model::FEzReceivedRewardPtr FGs2GlobalCounterReceivedRewardValueToEzReceivedReward(
    const FGs2GlobalCounterReceivedRewardValue Model
)
{
    return MakeShared<Gs2::UE5::GlobalCounter::Model::FEzReceivedReward>()
        ->WithCounterName(Model.CounterName)
        ->WithUserId(Model.UserId)
        ->WithTargetId(Model.TargetId)
        ->WithSeason(Model.Season)
        ->WithReceivedThresholds([&]{
            auto r = MakeShared<TArray<int64>>();
            for (auto v : Model.ReceivedThresholds) {
                r->Add(v);
            }
            return r;
        }());
}

UCLASS()
class BPGS2_API UGs2GlobalCounterReceivedRewardFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
};