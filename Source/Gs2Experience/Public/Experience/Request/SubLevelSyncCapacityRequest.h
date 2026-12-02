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

namespace Gs2::Experience::Request
{
    class FSubLevelSyncCapacityRequest;

    class GS2EXPERIENCE_API FSubLevelSyncCapacityRequest final : public TSharedFromThis<FSubLevelSyncCapacityRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> AccessTokenValue;
        TOptional<FString> ExperienceNameValue;
        TOptional<int32> CapacityValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FSubLevelSyncCapacityRequest();
        FSubLevelSyncCapacityRequest(
            const FSubLevelSyncCapacityRequest& From
        );
        ~FSubLevelSyncCapacityRequest() = default;

        TSharedPtr<FSubLevelSyncCapacityRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FSubLevelSyncCapacityRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FSubLevelSyncCapacityRequest> WithAccessToken(const TOptional<FString> AccessToken);
        TSharedPtr<FSubLevelSyncCapacityRequest> WithExperienceName(const TOptional<FString> ExperienceName);
        TSharedPtr<FSubLevelSyncCapacityRequest> WithCapacity(const TOptional<int32> Capacity);
        TSharedPtr<FSubLevelSyncCapacityRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetAccessToken() const;
        TOptional<FString> GetExperienceName() const;
        TOptional<int32> GetCapacity() const;
        FString GetCapacityString() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FSubLevelSyncCapacityRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSubLevelSyncCapacityRequest> FSubLevelSyncCapacityRequestPtr;
}