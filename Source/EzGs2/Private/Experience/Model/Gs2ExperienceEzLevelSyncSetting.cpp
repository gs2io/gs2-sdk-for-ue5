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

#include "Experience/Model/Gs2ExperienceEzLevelSyncSetting.h"

namespace Gs2::UE5::Experience::Model
{

    TSharedPtr<FEzLevelSyncSetting> FEzLevelSyncSetting::WithSourceCount(
        const TOptional<int32> SourceCount
    )
    {
        this->SourceCountValue = SourceCount;
        return SharedThis(this);
    }

    TSharedPtr<FEzLevelSyncSetting> FEzLevelSyncSetting::WithInitialCapacity(
        const TOptional<int32> InitialCapacity
    )
    {
        this->InitialCapacityValue = InitialCapacity;
        return SharedThis(this);
    }

    TSharedPtr<FEzLevelSyncSetting> FEzLevelSyncSetting::WithMaxCapacity(
        const TOptional<int32> MaxCapacity
    )
    {
        this->MaxCapacityValue = MaxCapacity;
        return SharedThis(this);
    }

    TSharedPtr<FEzLevelSyncSetting> FEzLevelSyncSetting::WithExceedRankCap(
        const TOptional<FString> ExceedRankCap
    )
    {
        this->ExceedRankCapValue = ExceedRankCap;
        return SharedThis(this);
    }
    TOptional<int32> FEzLevelSyncSetting::GetSourceCount() const
    {
        return SourceCountValue;
    }

    FString FEzLevelSyncSetting::GetSourceCountString() const
    {
        if (!SourceCountValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), SourceCountValue.GetValue());
    }
    TOptional<int32> FEzLevelSyncSetting::GetInitialCapacity() const
    {
        return InitialCapacityValue;
    }

    FString FEzLevelSyncSetting::GetInitialCapacityString() const
    {
        if (!InitialCapacityValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), InitialCapacityValue.GetValue());
    }
    TOptional<int32> FEzLevelSyncSetting::GetMaxCapacity() const
    {
        return MaxCapacityValue;
    }

    FString FEzLevelSyncSetting::GetMaxCapacityString() const
    {
        if (!MaxCapacityValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), MaxCapacityValue.GetValue());
    }
    TOptional<FString> FEzLevelSyncSetting::GetExceedRankCap() const
    {
        return ExceedRankCapValue;
    }

    Gs2::Experience::Model::FLevelSyncSettingPtr FEzLevelSyncSetting::ToModel() const
    {
        return MakeShared<Gs2::Experience::Model::FLevelSyncSetting>()
            ->WithSourceCount(SourceCountValue)
            ->WithInitialCapacity(InitialCapacityValue)
            ->WithMaxCapacity(MaxCapacityValue)
            ->WithExceedRankCap(ExceedRankCapValue);
    }

    TSharedPtr<FEzLevelSyncSetting> FEzLevelSyncSetting::FromModel(const Gs2::Experience::Model::FLevelSyncSettingPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzLevelSyncSetting>()
            ->WithSourceCount(Model->GetSourceCount())
            ->WithInitialCapacity(Model->GetInitialCapacity())
            ->WithMaxCapacity(Model->GetMaxCapacity())
            ->WithExceedRankCap(Model->GetExceedRankCap());
    }
}