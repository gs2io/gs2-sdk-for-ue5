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

#include "Experience/Model/Gs2ExperienceEzLevelSync.h"

namespace Gs2::UE5::Experience::Model
{

    TSharedPtr<FEzLevelSync> FEzLevelSync::WithExperienceName(
        const TOptional<FString> ExperienceName
    )
    {
        this->ExperienceNameValue = ExperienceName;
        return SharedThis(this);
    }

    TSharedPtr<FEzLevelSync> FEzLevelSync::WithPropertyIds(
        const TSharedPtr<TArray<FString>> PropertyIds
    )
    {
        this->PropertyIdsValue = PropertyIds;
        return SharedThis(this);
    }

    TSharedPtr<FEzLevelSync> FEzLevelSync::WithCapacity(
        const TOptional<int32> Capacity
    )
    {
        this->CapacityValue = Capacity;
        return SharedThis(this);
    }

    TSharedPtr<FEzLevelSync> FEzLevelSync::WithSyncRankValue(
        const TOptional<int64> SyncRankValue
    )
    {
        this->SyncRankValueValue = SyncRankValue;
        return SharedThis(this);
    }
    TOptional<FString> FEzLevelSync::GetExperienceName() const
    {
        return ExperienceNameValue;
    }
    TSharedPtr<TArray<FString>> FEzLevelSync::GetPropertyIds() const
    {
        return PropertyIdsValue;
    }
    TOptional<int32> FEzLevelSync::GetCapacity() const
    {
        return CapacityValue;
    }

    FString FEzLevelSync::GetCapacityString() const
    {
        if (!CapacityValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), CapacityValue.GetValue());
    }
    TOptional<int64> FEzLevelSync::GetSyncRankValue() const
    {
        return SyncRankValueValue;
    }

    FString FEzLevelSync::GetSyncRankValueString() const
    {
        if (!SyncRankValueValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), SyncRankValueValue.GetValue());
    }

    Gs2::Experience::Model::FLevelSyncPtr FEzLevelSync::ToModel() const
    {
        return MakeShared<Gs2::Experience::Model::FLevelSync>()
            ->WithExperienceName(ExperienceNameValue)
            ->WithPropertyIds(PropertyIdsValue)
            ->WithCapacity(CapacityValue)
            ->WithSyncRankValue(SyncRankValueValue);
    }

    TSharedPtr<FEzLevelSync> FEzLevelSync::FromModel(const Gs2::Experience::Model::FLevelSyncPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzLevelSync>()
            ->WithExperienceName(Model->GetExperienceName())
            ->WithPropertyIds(Model->GetPropertyIds())
            ->WithCapacity(Model->GetCapacity())
            ->WithSyncRankValue(Model->GetSyncRankValue());
    }
}