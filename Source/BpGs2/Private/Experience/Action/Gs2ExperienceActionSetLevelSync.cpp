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

#include "Experience/Action/Gs2ExperienceActionSetLevelSync.h"
#include "Core/BpGs2Constant.h"

UGs2ExperienceSetLevelSyncAsyncFunction::UGs2ExperienceSetLevelSyncAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2ExperienceSetLevelSyncAsyncFunction* UGs2ExperienceSetLevelSyncAsyncFunction::SetLevelSync(
    UObject* WorldContextObject,
    FGs2ExperienceOwnLevelSync LevelSync,
    TArray<FString> PropertyIds
)
{
    UGs2ExperienceSetLevelSyncAsyncFunction* Action = NewObject<UGs2ExperienceSetLevelSyncAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (LevelSync.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2ExperienceSetLevelSyncAsyncFunction::SetLevelSync] LevelSync parameter specification is missing."))
        return Action;
    }
    Action->LevelSync = LevelSync;
    Action->PropertyIds = PropertyIds;
    return Action;
}

void UGs2ExperienceSetLevelSyncAsyncFunction::Activate()
{
    if (LevelSync.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2ExperienceSetLevelSyncAsyncFunction] LevelSync parameter specification is missing."))
        return;
    }

    auto Future = LevelSync.Value->SetLevelSync(
        PropertyIds
    );
    Future->GetTask().OnSuccessDelegate().BindLambda([&](auto Result)
    {
        FGs2ExperienceOwnLevelSync ReturnLevelSync;
        ReturnLevelSync.Value = Result;
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnLevelSync, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](auto Error)
    {
        FGs2ExperienceOwnLevelSync ReturnLevelSync;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnLevelSync, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}