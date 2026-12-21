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

#include "GlobalCounter/Model/Gs2GlobalCounterEzTransactionResult.h"
#include "GlobalCounter/Model/Gs2GlobalCounterVerifyActionResult.h"
#include "GlobalCounter/Model/Gs2GlobalCounterConsumeActionResult.h"
#include "GlobalCounter/Model/Gs2GlobalCounterAcquireActionResult.h"
#include "Gs2GlobalCounterTransactionResult.generated.h"

USTRUCT(BlueprintType)
struct FGs2GlobalCounterTransactionResult
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString TransactionId = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    TArray<FGs2GlobalCounterVerifyActionResult> VerifyResults = TArray<FGs2GlobalCounterVerifyActionResult>();
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    TArray<FGs2GlobalCounterConsumeActionResult> ConsumeResults = TArray<FGs2GlobalCounterConsumeActionResult>();
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    TArray<FGs2GlobalCounterAcquireActionResult> AcquireResults = TArray<FGs2GlobalCounterAcquireActionResult>();
};

inline FGs2GlobalCounterTransactionResult EzTransactionResultToFGs2GlobalCounterTransactionResult(
    const Gs2::UE5::GlobalCounter::Model::FEzTransactionResultPtr Model
)
{
    FGs2GlobalCounterTransactionResult Value;
    Value.TransactionId = Model->GetTransactionId() ? *Model->GetTransactionId() : "";
    Value.VerifyResults = Model->GetVerifyResults() ? [&]
    {
        TArray<FGs2GlobalCounterVerifyActionResult> r;
        for (auto v : *Model->GetVerifyResults())
        {r.Add(EzVerifyActionResultToFGs2GlobalCounterVerifyActionResult(v));
        }
        return r;
    }() : TArray<FGs2GlobalCounterVerifyActionResult>();
    Value.ConsumeResults = Model->GetConsumeResults() ? [&]
    {
        TArray<FGs2GlobalCounterConsumeActionResult> r;
        for (auto v : *Model->GetConsumeResults())
        {r.Add(EzConsumeActionResultToFGs2GlobalCounterConsumeActionResult(v));
        }
        return r;
    }() : TArray<FGs2GlobalCounterConsumeActionResult>();
    Value.AcquireResults = Model->GetAcquireResults() ? [&]
    {
        TArray<FGs2GlobalCounterAcquireActionResult> r;
        for (auto v : *Model->GetAcquireResults())
        {r.Add(EzAcquireActionResultToFGs2GlobalCounterAcquireActionResult(v));
        }
        return r;
    }() : TArray<FGs2GlobalCounterAcquireActionResult>();
    return Value;
}

inline Gs2::UE5::GlobalCounter::Model::FEzTransactionResultPtr FGs2GlobalCounterTransactionResultToEzTransactionResult(
    const FGs2GlobalCounterTransactionResult Model
)
{
    return MakeShared<Gs2::UE5::GlobalCounter::Model::FEzTransactionResult>()
        ->WithTransactionId(Model.TransactionId)
        ->WithVerifyResults([&]{
            auto r = MakeShared<TArray<Gs2::UE5::GlobalCounter::Model::FEzVerifyActionResultPtr>>();
            for (auto v : Model.VerifyResults) {
                r->Add(FGs2GlobalCounterVerifyActionResultToEzVerifyActionResult(v));
            }
            return r;
        }())
        ->WithConsumeResults([&]{
            auto r = MakeShared<TArray<Gs2::UE5::GlobalCounter::Model::FEzConsumeActionResultPtr>>();
            for (auto v : Model.ConsumeResults) {
                r->Add(FGs2GlobalCounterConsumeActionResultToEzConsumeActionResult(v));
            }
            return r;
        }())
        ->WithAcquireResults([&]{
            auto r = MakeShared<TArray<Gs2::UE5::GlobalCounter::Model::FEzAcquireActionResultPtr>>();
            for (auto v : Model.AcquireResults) {
                r->Add(FGs2GlobalCounterAcquireActionResultToEzAcquireActionResult(v));
            }
            return r;
        }());
}