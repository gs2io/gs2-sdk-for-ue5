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

#include "SerialKey/Model/Gs2SerialKeyEzAcquireAction.h"
#include "Gs2SerialKeyAcquireAction.generated.h"

USTRUCT(BlueprintType)
struct FGs2SerialKeyAcquireAction
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString Action = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString Request = "";
};

inline FGs2SerialKeyAcquireAction EzAcquireActionToFGs2SerialKeyAcquireAction(
    const Gs2::UE5::SerialKey::Model::FEzAcquireActionPtr Model
)
{
    FGs2SerialKeyAcquireAction Value;
    Value.Action = Model->GetAction() ? *Model->GetAction() : "";
    Value.Request = Model->GetRequest() ? *Model->GetRequest() : "";
    return Value;
}

inline Gs2::UE5::SerialKey::Model::FEzAcquireActionPtr FGs2SerialKeyAcquireActionToEzAcquireAction(
    const FGs2SerialKeyAcquireAction Model
)
{
    return MakeShared<Gs2::UE5::SerialKey::Model::FEzAcquireAction>()
        ->WithAction(Model.Action)
        ->WithRequest(Model.Request);
}