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

#include "JobQueue/Model/Gs2JobQueueEzAcquireAction.h"
#include "Gs2JobQueueAcquireAction.generated.h"

USTRUCT(BlueprintType)
struct FGs2JobQueueAcquireAction
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString Action = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString Request = "";
};

inline FGs2JobQueueAcquireAction EzAcquireActionToFGs2JobQueueAcquireAction(
    const Gs2::UE5::JobQueue::Model::FEzAcquireActionPtr Model
)
{
    FGs2JobQueueAcquireAction Value;
    Value.Action = Model->GetAction() ? *Model->GetAction() : "";
    Value.Request = Model->GetRequest() ? *Model->GetRequest() : "";
    return Value;
}

inline Gs2::UE5::JobQueue::Model::FEzAcquireActionPtr FGs2JobQueueAcquireActionToEzAcquireAction(
    const FGs2JobQueueAcquireAction Model
)
{
    return MakeShared<Gs2::UE5::JobQueue::Model::FEzAcquireAction>()
        ->WithAction(Model.Action)
        ->WithRequest(Model.Request);
}