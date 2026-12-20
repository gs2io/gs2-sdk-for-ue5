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

#include "GlobalCounter/Model/Gs2GlobalCounterEzCounterReward.h"
#include "GlobalCounter/Model/Gs2GlobalCounterAcquireAction.h"
#include "Gs2GlobalCounterCounterReward.generated.h"

USTRUCT(BlueprintType)
struct FGs2GlobalCounterCounterReward
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    int64 Threshold = 0;
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    TArray<FGs2GlobalCounterAcquireAction> AcquireActions = TArray<FGs2GlobalCounterAcquireAction>();
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    int64 MinimumContribution = 0;
};

inline FGs2GlobalCounterCounterReward EzCounterRewardToFGs2GlobalCounterCounterReward(
    const Gs2::UE5::GlobalCounter::Model::FEzCounterRewardPtr Model
)
{
    FGs2GlobalCounterCounterReward Value;
    Value.Threshold = Model->GetThreshold() ? *Model->GetThreshold() : 0;
    Value.AcquireActions = Model->GetAcquireActions() ? [&]
    {
        TArray<FGs2GlobalCounterAcquireAction> r;
        for (auto v : *Model->GetAcquireActions())
        {r.Add(EzAcquireActionToFGs2GlobalCounterAcquireAction(v));
        }
        return r;
    }() : TArray<FGs2GlobalCounterAcquireAction>();
    Value.MinimumContribution = Model->GetMinimumContribution() ? *Model->GetMinimumContribution() : 0;
    return Value;
}

inline Gs2::UE5::GlobalCounter::Model::FEzCounterRewardPtr FGs2GlobalCounterCounterRewardToEzCounterReward(
    const FGs2GlobalCounterCounterReward Model
)
{
    return MakeShared<Gs2::UE5::GlobalCounter::Model::FEzCounterReward>()
        ->WithThreshold(Model.Threshold)
        ->WithAcquireActions([&]{
            auto r = MakeShared<TArray<Gs2::UE5::GlobalCounter::Model::FEzAcquireActionPtr>>();
            for (auto v : Model.AcquireActions) {
                r->Add(FGs2GlobalCounterAcquireActionToEzAcquireAction(v));
            }
            return r;
        }())
        ->WithMinimumContribution(Model.MinimumContribution);
}