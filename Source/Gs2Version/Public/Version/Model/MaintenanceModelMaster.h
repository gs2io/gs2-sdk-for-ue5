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

namespace Gs2::Version::Model
{
    class GS2VERSION_API FMaintenanceModelMaster final : public FGs2Object, public TSharedFromThis<FMaintenanceModelMaster>
    {
        TOptional<FString> MaintenanceModelIdValue;
        TOptional<FString> NameValue;
        TOptional<FString> DescriptionValue;
        TOptional<FString> MetadataValue;
        TOptional<FString> ScheduleEventIdValue;
        TOptional<FString> DenySecurityPolicyIdValue;
        TSharedPtr<TArray<FString>> AllowUserIdsValue;
        TOptional<int64> CreatedAtValue;
        TOptional<int64> UpdatedAtValue;
        TOptional<int64> RevisionValue;

    public:
        FMaintenanceModelMaster();
        FMaintenanceModelMaster(
            const FMaintenanceModelMaster& From
        );
        virtual ~FMaintenanceModelMaster() override = default;

        TSharedPtr<FMaintenanceModelMaster> WithMaintenanceModelId(const TOptional<FString> MaintenanceModelId);
        TSharedPtr<FMaintenanceModelMaster> WithName(const TOptional<FString> Name);
        TSharedPtr<FMaintenanceModelMaster> WithDescription(const TOptional<FString> Description);
        TSharedPtr<FMaintenanceModelMaster> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FMaintenanceModelMaster> WithScheduleEventId(const TOptional<FString> ScheduleEventId);
        TSharedPtr<FMaintenanceModelMaster> WithDenySecurityPolicyId(const TOptional<FString> DenySecurityPolicyId);
        TSharedPtr<FMaintenanceModelMaster> WithAllowUserIds(const TSharedPtr<TArray<FString>> AllowUserIds);
        TSharedPtr<FMaintenanceModelMaster> WithCreatedAt(const TOptional<int64> CreatedAt);
        TSharedPtr<FMaintenanceModelMaster> WithUpdatedAt(const TOptional<int64> UpdatedAt);
        TSharedPtr<FMaintenanceModelMaster> WithRevision(const TOptional<int64> Revision);

        TOptional<FString> GetMaintenanceModelId() const;
        TOptional<FString> GetName() const;
        TOptional<FString> GetDescription() const;
        TOptional<FString> GetMetadata() const;
        TOptional<FString> GetScheduleEventId() const;
        TOptional<FString> GetDenySecurityPolicyId() const;
        TSharedPtr<TArray<FString>> GetAllowUserIds() const;
        TOptional<int64> GetCreatedAt() const;
        FString GetCreatedAtString() const;
        TOptional<int64> GetUpdatedAt() const;
        FString GetUpdatedAtString() const;
        TOptional<int64> GetRevision() const;
        FString GetRevisionString() const;

        static TOptional<FString> GetRegionFromGrn(const FString Grn);
        static TOptional<FString> GetOwnerIdFromGrn(const FString Grn);
        static TOptional<FString> GetNamespaceNameFromGrn(const FString Grn);
        static TOptional<FString> GetMaintenanceNameFromGrn(const FString Grn);

        static TSharedPtr<FMaintenanceModelMaster> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FMaintenanceModelMaster, ESPMode::ThreadSafe> FMaintenanceModelMasterPtr;
}