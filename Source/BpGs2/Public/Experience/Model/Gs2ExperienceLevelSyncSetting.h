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

#include "Experience/Model/Gs2ExperienceEzLevelSyncSetting.h"
#include "Gs2ExperienceLevelSyncSetting.generated.h"

USTRUCT(BlueprintType)
struct FGs2ExperienceLevelSyncSetting
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    int32 SourceCount = 0;
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    int32 InitialCapacity = 0;
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    int32 MaxCapacity = 0;
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString ExceedRankCap = "";
};

inline FGs2ExperienceLevelSyncSetting EzLevelSyncSettingToFGs2ExperienceLevelSyncSetting(
    const Gs2::UE5::Experience::Model::FEzLevelSyncSettingPtr Model
)
{
    FGs2ExperienceLevelSyncSetting Value;
    Value.SourceCount = Model->GetSourceCount() ? *Model->GetSourceCount() : 0;
    Value.InitialCapacity = Model->GetInitialCapacity() ? *Model->GetInitialCapacity() : 0;
    Value.MaxCapacity = Model->GetMaxCapacity() ? *Model->GetMaxCapacity() : 0;
    Value.ExceedRankCap = Model->GetExceedRankCap() ? *Model->GetExceedRankCap() : "";
    return Value;
}

inline Gs2::UE5::Experience::Model::FEzLevelSyncSettingPtr FGs2ExperienceLevelSyncSettingToEzLevelSyncSetting(
    const FGs2ExperienceLevelSyncSetting Model
)
{
    return MakeShared<Gs2::UE5::Experience::Model::FEzLevelSyncSetting>()
        ->WithSourceCount(Model.SourceCount)
        ->WithInitialCapacity(Model.InitialCapacity)
        ->WithMaxCapacity(Model.MaxCapacity)
        ->WithExceedRankCap(Model.ExceedRankCap);
}