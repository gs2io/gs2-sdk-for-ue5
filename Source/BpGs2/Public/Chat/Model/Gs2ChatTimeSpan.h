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

#include "Chat/Model/Gs2ChatEzTimeSpan.h"
#include "Gs2ChatTimeSpan.generated.h"

USTRUCT(BlueprintType)
struct FGs2ChatTimeSpan
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    int32 Days = 0;
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    int32 Hours = 0;
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    int32 Minutes = 0;
};

inline FGs2ChatTimeSpan EzTimeSpanToFGs2ChatTimeSpan(
    const Gs2::UE5::Chat::Model::FEzTimeSpanPtr Model
)
{
    FGs2ChatTimeSpan Value;
    Value.Days = Model->GetDays() ? *Model->GetDays() : 0;
    Value.Hours = Model->GetHours() ? *Model->GetHours() : 0;
    Value.Minutes = Model->GetMinutes() ? *Model->GetMinutes() : 0;
    return Value;
}

inline Gs2::UE5::Chat::Model::FEzTimeSpanPtr FGs2ChatTimeSpanToEzTimeSpan(
    const FGs2ChatTimeSpan Model
)
{
    return MakeShared<Gs2::UE5::Chat::Model::FEzTimeSpan>()
        ->WithDays(Model.Days)
        ->WithHours(Model.Hours)
        ->WithMinutes(Model.Minutes);
}