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

namespace Gs2::Experience::Model
{
    class GS2EXPERIENCE_API FLevelSyncSetting final : public FGs2Object, public TSharedFromThis<FLevelSyncSetting>
    {
        TOptional<int32> SourceCountValue;
        TOptional<int32> InitialCapacityValue;
        TOptional<int32> MaxCapacityValue;
        TOptional<FString> ExceedRankCapValue;

    public:
        FLevelSyncSetting();
        FLevelSyncSetting(
            const FLevelSyncSetting& From
        );
        virtual ~FLevelSyncSetting() override = default;

        TSharedPtr<FLevelSyncSetting> WithSourceCount(const TOptional<int32> SourceCount);
        TSharedPtr<FLevelSyncSetting> WithInitialCapacity(const TOptional<int32> InitialCapacity);
        TSharedPtr<FLevelSyncSetting> WithMaxCapacity(const TOptional<int32> MaxCapacity);
        TSharedPtr<FLevelSyncSetting> WithExceedRankCap(const TOptional<FString> ExceedRankCap);

        TOptional<int32> GetSourceCount() const;
        FString GetSourceCountString() const;
        TOptional<int32> GetInitialCapacity() const;
        FString GetInitialCapacityString() const;
        TOptional<int32> GetMaxCapacity() const;
        FString GetMaxCapacityString() const;
        TOptional<FString> GetExceedRankCap() const;


        static TSharedPtr<FLevelSyncSetting> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FLevelSyncSetting, ESPMode::ThreadSafe> FLevelSyncSettingPtr;
}