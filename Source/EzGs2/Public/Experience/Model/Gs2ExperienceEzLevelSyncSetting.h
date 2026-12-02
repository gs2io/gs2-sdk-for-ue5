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
#include "Experience/Model/LevelSyncSetting.h"

namespace Gs2::UE5::Experience::Model
{
	class EZGS2_API FEzLevelSyncSetting final : public TSharedFromThis<FEzLevelSyncSetting>
	{
        TOptional<int32> SourceCountValue;
        TOptional<int32> InitialCapacityValue;
        TOptional<int32> MaxCapacityValue;
        TOptional<FString> ExceedRankCapValue;

	public:
        TSharedPtr<FEzLevelSyncSetting> WithSourceCount(const TOptional<int32> SourceCount);
        TSharedPtr<FEzLevelSyncSetting> WithInitialCapacity(const TOptional<int32> InitialCapacity);
        TSharedPtr<FEzLevelSyncSetting> WithMaxCapacity(const TOptional<int32> MaxCapacity);
        TSharedPtr<FEzLevelSyncSetting> WithExceedRankCap(const TOptional<FString> ExceedRankCap);

        TOptional<int32> GetSourceCount() const;
        FString GetSourceCountString() const;

        TOptional<int32> GetInitialCapacity() const;
        FString GetInitialCapacityString() const;

        TOptional<int32> GetMaxCapacity() const;
        FString GetMaxCapacityString() const;

        TOptional<FString> GetExceedRankCap() const;

        Gs2::Experience::Model::FLevelSyncSettingPtr ToModel() const;
        static TSharedPtr<FEzLevelSyncSetting> FromModel(Gs2::Experience::Model::FLevelSyncSettingPtr Model);
    };
    typedef TSharedPtr<FEzLevelSyncSetting> FEzLevelSyncSettingPtr;
}