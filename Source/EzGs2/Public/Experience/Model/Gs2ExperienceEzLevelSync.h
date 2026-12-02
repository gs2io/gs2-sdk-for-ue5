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
#include "Experience/Model/LevelSync.h"

namespace Gs2::UE5::Experience::Model
{
	class EZGS2_API FEzLevelSync final : public TSharedFromThis<FEzLevelSync>
	{
        TOptional<FString> ExperienceNameValue;
        TSharedPtr<TArray<FString>> PropertyIdsValue;
        TOptional<int32> CapacityValue;
        TOptional<int64> SyncRankValueValue;

	public:
        TSharedPtr<FEzLevelSync> WithExperienceName(const TOptional<FString> ExperienceName);
        TSharedPtr<FEzLevelSync> WithPropertyIds(const TSharedPtr<TArray<FString>> PropertyIds);
        TSharedPtr<FEzLevelSync> WithCapacity(const TOptional<int32> Capacity);
        TSharedPtr<FEzLevelSync> WithSyncRankValue(const TOptional<int64> SyncRankValue);

        TOptional<FString> GetExperienceName() const;

        TSharedPtr<TArray<FString>> GetPropertyIds() const;

        TOptional<int32> GetCapacity() const;
        FString GetCapacityString() const;

        TOptional<int64> GetSyncRankValue() const;
        FString GetSyncRankValueString() const;

        Gs2::Experience::Model::FLevelSyncPtr ToModel() const;
        static TSharedPtr<FEzLevelSync> FromModel(Gs2::Experience::Model::FLevelSyncPtr Model);
    };
    typedef TSharedPtr<FEzLevelSync> FEzLevelSyncPtr;
}