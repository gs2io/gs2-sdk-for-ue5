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
    class GS2EXPERIENCE_API FLevelSync final : public FGs2Object, public TSharedFromThis<FLevelSync>
    {
        TOptional<FString> LevelSyncIdValue;
        TOptional<FString> ExperienceNameValue;
        TOptional<FString> UserIdValue;
        TSharedPtr<TArray<FString>> PropertyIdsValue;
        TOptional<int32> CapacityValue;
        TOptional<int64> SyncRankValueValue;
        TOptional<int64> CreatedAtValue;
        TOptional<int64> UpdatedAtValue;
        TOptional<int64> RevisionValue;

    public:
        FLevelSync();
        FLevelSync(
            const FLevelSync& From
        );
        virtual ~FLevelSync() override = default;

        TSharedPtr<FLevelSync> WithLevelSyncId(const TOptional<FString> LevelSyncId);
        TSharedPtr<FLevelSync> WithExperienceName(const TOptional<FString> ExperienceName);
        TSharedPtr<FLevelSync> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FLevelSync> WithPropertyIds(const TSharedPtr<TArray<FString>> PropertyIds);
        TSharedPtr<FLevelSync> WithCapacity(const TOptional<int32> Capacity);
        TSharedPtr<FLevelSync> WithSyncRankValue(const TOptional<int64> SyncRankValue);
        TSharedPtr<FLevelSync> WithCreatedAt(const TOptional<int64> CreatedAt);
        TSharedPtr<FLevelSync> WithUpdatedAt(const TOptional<int64> UpdatedAt);
        TSharedPtr<FLevelSync> WithRevision(const TOptional<int64> Revision);

        TOptional<FString> GetLevelSyncId() const;
        TOptional<FString> GetExperienceName() const;
        TOptional<FString> GetUserId() const;
        TSharedPtr<TArray<FString>> GetPropertyIds() const;
        TOptional<int32> GetCapacity() const;
        FString GetCapacityString() const;
        TOptional<int64> GetSyncRankValue() const;
        FString GetSyncRankValueString() const;
        TOptional<int64> GetCreatedAt() const;
        FString GetCreatedAtString() const;
        TOptional<int64> GetUpdatedAt() const;
        FString GetUpdatedAtString() const;
        TOptional<int64> GetRevision() const;
        FString GetRevisionString() const;

        static TOptional<FString> GetRegionFromGrn(const FString Grn);
        static TOptional<FString> GetOwnerIdFromGrn(const FString Grn);
        static TOptional<FString> GetNamespaceNameFromGrn(const FString Grn);
        static TOptional<FString> GetUserIdFromGrn(const FString Grn);
        static TOptional<FString> GetExperienceNameFromGrn(const FString Grn);

        static TSharedPtr<FLevelSync> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FLevelSync, ESPMode::ThreadSafe> FLevelSyncPtr;
}