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

#include "Experience/Action/Gs2ExperienceLevelSyncGetValue.h"
#include "Core/BpGs2Constant.h"

UGs2ExperienceLevelSyncGetValueAsyncFunction::UGs2ExperienceLevelSyncGetValueAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2ExperienceLevelSyncGetValueAsyncFunction* UGs2ExperienceLevelSyncGetValueAsyncFunction::LevelSyncGetValue(
    UObject* WorldContextObject,
    FGs2ExperienceOwnLevelSync LevelSync
)
{
    UGs2ExperienceLevelSyncGetValueAsyncFunction* Action = NewObject<UGs2ExperienceLevelSyncGetValueAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (LevelSync.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2ExperienceLevelSyncGetValueAsyncFunction::LevelSyncGetValue] LevelSync parameter specification is missing."))
        return Action;
    }
    Action->LevelSync = LevelSync;
    return Action;
}

void UGs2ExperienceLevelSyncGetValueAsyncFunction::Activate()
{
    auto Future = LevelSync.Value->Model();
    Future->GetTask().OnSuccessDelegate().BindLambda([&](const auto Result)
    {
        auto ReturnValue = EzLevelSyncToFGs2ExperienceLevelSyncValue(Result);
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnValue, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](const auto Error)
    {
        FGs2ExperienceLevelSyncValue ReturnLevelSync;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnLevelSync, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}