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
#include "Dom/JsonObject.h"

namespace Gs2::Version::Request
{
    class FUpdateMaintenanceModelMasterRequest;

    class GS2VERSION_API FUpdateMaintenanceModelMasterRequest final : public TSharedFromThis<FUpdateMaintenanceModelMasterRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> MaintenanceNameValue;
        TOptional<FString> DescriptionValue;
        TOptional<FString> MetadataValue;
        TOptional<FString> ScheduleEventIdValue;
        TOptional<FString> DenySecurityPolicyIdValue;
        TSharedPtr<TArray<FString>> AllowUserIdsValue;
        
    public:
        
        FUpdateMaintenanceModelMasterRequest();
        FUpdateMaintenanceModelMasterRequest(
            const FUpdateMaintenanceModelMasterRequest& From
        );
        ~FUpdateMaintenanceModelMasterRequest() = default;

        TSharedPtr<FUpdateMaintenanceModelMasterRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FUpdateMaintenanceModelMasterRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FUpdateMaintenanceModelMasterRequest> WithMaintenanceName(const TOptional<FString> MaintenanceName);
        TSharedPtr<FUpdateMaintenanceModelMasterRequest> WithDescription(const TOptional<FString> Description);
        TSharedPtr<FUpdateMaintenanceModelMasterRequest> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FUpdateMaintenanceModelMasterRequest> WithScheduleEventId(const TOptional<FString> ScheduleEventId);
        TSharedPtr<FUpdateMaintenanceModelMasterRequest> WithDenySecurityPolicyId(const TOptional<FString> DenySecurityPolicyId);
        TSharedPtr<FUpdateMaintenanceModelMasterRequest> WithAllowUserIds(
            const TSharedPtr<TArray<FString>> AllowUserIds);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetMaintenanceName() const;
        TOptional<FString> GetDescription() const;
        TOptional<FString> GetMetadata() const;
        TOptional<FString> GetScheduleEventId() const;
        TOptional<FString> GetDenySecurityPolicyId() const;
        TSharedPtr<TArray<FString>> GetAllowUserIds() const;

        static TSharedPtr<FUpdateMaintenanceModelMasterRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateMaintenanceModelMasterRequest> FUpdateMaintenanceModelMasterRequestPtr;
}