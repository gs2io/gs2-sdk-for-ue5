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

#include "Mission/Model/CompletedMissionTask.h"

namespace Gs2::Mission::Model
{
    FCompletedMissionTask::FCompletedMissionTask():
        MissionGroupNameValue(TOptional<FString>()),
        MissionTaskNameValue(TOptional<FString>())
    {
    }

    FCompletedMissionTask::FCompletedMissionTask(
        const FCompletedMissionTask& From
    ):
        MissionGroupNameValue(From.MissionGroupNameValue),
        MissionTaskNameValue(From.MissionTaskNameValue)
    {
    }

    TSharedPtr<FCompletedMissionTask> FCompletedMissionTask::WithMissionGroupName(
        const TOptional<FString> MissionGroupName
    )
    {
        this->MissionGroupNameValue = MissionGroupName;
        return SharedThis(this);
    }

    TSharedPtr<FCompletedMissionTask> FCompletedMissionTask::WithMissionTaskName(
        const TOptional<FString> MissionTaskName
    )
    {
        this->MissionTaskNameValue = MissionTaskName;
        return SharedThis(this);
    }
    TOptional<FString> FCompletedMissionTask::GetMissionGroupName() const
    {
        return MissionGroupNameValue;
    }
    TOptional<FString> FCompletedMissionTask::GetMissionTaskName() const
    {
        return MissionTaskNameValue;
    }

    TSharedPtr<FCompletedMissionTask> FCompletedMissionTask::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCompletedMissionTask>()
            ->WithMissionGroupName(Data->HasField(ANSI_TO_TCHAR("missionGroupName")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("missionGroupName"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMissionTaskName(Data->HasField(ANSI_TO_TCHAR("missionTaskName")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("missionTaskName"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FCompletedMissionTask::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (MissionGroupNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("missionGroupName"), MissionGroupNameValue.GetValue());
        }
        if (MissionTaskNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("missionTaskName"), MissionTaskNameValue.GetValue());
        }
        return JsonRootObject;
    }

    FString FCompletedMissionTask::TypeName = "CompletedMissionTask";
}