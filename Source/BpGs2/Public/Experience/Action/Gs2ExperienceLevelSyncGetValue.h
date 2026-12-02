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
#include "Experience/Model/Gs2ExperienceLevelSync.h"
#include "Experience/Model/Gs2ExperienceLevelSync.h"
#include "../../Core/Model/Gs2Error.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2ExperienceLevelSyncGetValue.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2ExperienceLevelSyncGetValueSuccessDelegate, FGs2ExperienceLevelSyncValue, Value, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2ExperienceLevelSyncGetValueErrorDelegate, FGs2ExperienceLevelSyncValue, Value, const FGs2Error, Error);

UCLASS()
class BPGS2_API UGs2ExperienceLevelSyncGetValueAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2ExperienceOwnLevelSync LevelSync;

public:

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2ExperienceLevelSyncGetValueSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2ExperienceLevelSyncGetValueErrorDelegate OnError;

    UGs2ExperienceLevelSyncGetValueAsyncFunction(const FObjectInitializer& ObjectInitializer);

    UFUNCTION(BlueprintCallable, DisplayName="Gs2::Experience::Fetch::GetValueOfLevelSync", Category="Game Server Services|GS2-Experience|Namespace|User|LevelSync|Fetch", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2ExperienceLevelSyncGetValueAsyncFunction* LevelSyncGetValue(
        UObject* WorldContextObject,
        FGs2ExperienceOwnLevelSync LevelSync
    );

    virtual void Activate() override;
};