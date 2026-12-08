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

#include "Mission/Model/Gs2MissionEzCompletedMissionTask.h"

namespace Gs2::UE5::Mission::Model
{

    TSharedPtr<FEzCompletedMissionTask> FEzCompletedMissionTask::WithMissionGroupName(
        const TOptional<FString> MissionGroupName
    )
    {
        this->MissionGroupNameValue = MissionGroupName;
        return SharedThis(this);
    }

    TSharedPtr<FEzCompletedMissionTask> FEzCompletedMissionTask::WithMissionTaskName(
        const TOptional<FString> MissionTaskName
    )
    {
        this->MissionTaskNameValue = MissionTaskName;
        return SharedThis(this);
    }
    TOptional<FString> FEzCompletedMissionTask::GetMissionGroupName() const
    {
        return MissionGroupNameValue;
    }
    TOptional<FString> FEzCompletedMissionTask::GetMissionTaskName() const
    {
        return MissionTaskNameValue;
    }

    Gs2::Mission::Model::FCompletedMissionTaskPtr FEzCompletedMissionTask::ToModel() const
    {
        return MakeShared<Gs2::Mission::Model::FCompletedMissionTask>()
            ->WithMissionGroupName(MissionGroupNameValue)
            ->WithMissionTaskName(MissionTaskNameValue);
    }

    TSharedPtr<FEzCompletedMissionTask> FEzCompletedMissionTask::FromModel(const Gs2::Mission::Model::FCompletedMissionTaskPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzCompletedMissionTask>()
            ->WithMissionGroupName(Model->GetMissionGroupName())
            ->WithMissionTaskName(Model->GetMissionTaskName());
    }
}