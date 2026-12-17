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
    class FCreateMaintenanceModelMasterRequest;

    class GS2VERSION_API FCreateMaintenanceModelMasterRequest final : public TSharedFromThis<FCreateMaintenanceModelMasterRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> NameValue;
        TOptional<FString> DescriptionValue;
        TOptional<FString> MetadataValue;
        TOptional<FString> ScheduleEventIdValue;
        TOptional<FString> DenySecurityPolicyIdValue;
        TSharedPtr<TArray<FString>> AllowUserIdsValue;
        
    public:
        
        FCreateMaintenanceModelMasterRequest();
        FCreateMaintenanceModelMasterRequest(
            const FCreateMaintenanceModelMasterRequest& From
        );
        ~FCreateMaintenanceModelMasterRequest() = default;

        TSharedPtr<FCreateMaintenanceModelMasterRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FCreateMaintenanceModelMasterRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FCreateMaintenanceModelMasterRequest> WithName(const TOptional<FString> Name);
        TSharedPtr<FCreateMaintenanceModelMasterRequest> WithDescription(const TOptional<FString> Description);
        TSharedPtr<FCreateMaintenanceModelMasterRequest> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FCreateMaintenanceModelMasterRequest> WithScheduleEventId(const TOptional<FString> ScheduleEventId);
        TSharedPtr<FCreateMaintenanceModelMasterRequest> WithDenySecurityPolicyId(const TOptional<FString> DenySecurityPolicyId);
        TSharedPtr<FCreateMaintenanceModelMasterRequest> WithAllowUserIds(
            const TSharedPtr<TArray<FString>> AllowUserIds);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetName() const;
        TOptional<FString> GetDescription() const;
        TOptional<FString> GetMetadata() const;
        TOptional<FString> GetScheduleEventId() const;
        TOptional<FString> GetDenySecurityPolicyId() const;
        TSharedPtr<TArray<FString>> GetAllowUserIds() const;

        static TSharedPtr<FCreateMaintenanceModelMasterRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequestPtr;
}