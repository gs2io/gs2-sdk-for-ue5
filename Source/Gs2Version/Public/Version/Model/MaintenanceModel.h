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
    class GS2VERSION_API FMaintenanceModel final : public FGs2Object, public TSharedFromThis<FMaintenanceModel>
    {
        TOptional<FString> MaintenanceModelIdValue;
        TOptional<FString> NameValue;
        TOptional<FString> MetadataValue;
        TOptional<FString> ScheduleEventIdValue;
        TOptional<FString> DenySecurityPolicyIdValue;
        TSharedPtr<TArray<FString>> AllowUserIdsValue;

    public:
        FMaintenanceModel();
        FMaintenanceModel(
            const FMaintenanceModel& From
        );
        virtual ~FMaintenanceModel() override = default;

        TSharedPtr<FMaintenanceModel> WithMaintenanceModelId(const TOptional<FString> MaintenanceModelId);
        TSharedPtr<FMaintenanceModel> WithName(const TOptional<FString> Name);
        TSharedPtr<FMaintenanceModel> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FMaintenanceModel> WithScheduleEventId(const TOptional<FString> ScheduleEventId);
        TSharedPtr<FMaintenanceModel> WithDenySecurityPolicyId(const TOptional<FString> DenySecurityPolicyId);
        TSharedPtr<FMaintenanceModel> WithAllowUserIds(const TSharedPtr<TArray<FString>> AllowUserIds);

        TOptional<FString> GetMaintenanceModelId() const;
        TOptional<FString> GetName() const;
        TOptional<FString> GetMetadata() const;
        TOptional<FString> GetScheduleEventId() const;
        TOptional<FString> GetDenySecurityPolicyId() const;
        TSharedPtr<TArray<FString>> GetAllowUserIds() const;

        static TOptional<FString> GetRegionFromGrn(const FString Grn);
        static TOptional<FString> GetOwnerIdFromGrn(const FString Grn);
        static TOptional<FString> GetNamespaceNameFromGrn(const FString Grn);
        static TOptional<FString> GetMaintenanceNameFromGrn(const FString Grn);

        static TSharedPtr<FMaintenanceModel> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FMaintenanceModel, ESPMode::ThreadSafe> FMaintenanceModelPtr;
}