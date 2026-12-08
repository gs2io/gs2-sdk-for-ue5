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
#include "Core/Gs2Object.h"

namespace Gs2::Mission::Model
{
    class GS2MISSION_API FCompletedMissionTask final : public FGs2Object, public TSharedFromThis<FCompletedMissionTask>
    {
        TOptional<FString> MissionGroupNameValue;
        TOptional<FString> MissionTaskNameValue;

    public:
        FCompletedMissionTask();
        FCompletedMissionTask(
            const FCompletedMissionTask& From
        );
        virtual ~FCompletedMissionTask() override = default;

        TSharedPtr<FCompletedMissionTask> WithMissionGroupName(const TOptional<FString> MissionGroupName);
        TSharedPtr<FCompletedMissionTask> WithMissionTaskName(const TOptional<FString> MissionTaskName);

        TOptional<FString> GetMissionGroupName() const;
        TOptional<FString> GetMissionTaskName() const;


        static TSharedPtr<FCompletedMissionTask> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FCompletedMissionTask, ESPMode::ThreadSafe> FCompletedMissionTaskPtr;
}