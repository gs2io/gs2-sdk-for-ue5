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
    class FSetLevelSyncRequest;

    class GS2EXPERIENCE_API FSetLevelSyncRequest final : public TSharedFromThis<FSetLevelSyncRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> AccessTokenValue;
        TOptional<FString> ExperienceNameValue;
        TSharedPtr<TArray<FString>> PropertyIdsValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FSetLevelSyncRequest();
        FSetLevelSyncRequest(
            const FSetLevelSyncRequest& From
        );
        ~FSetLevelSyncRequest() = default;

        TSharedPtr<FSetLevelSyncRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FSetLevelSyncRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FSetLevelSyncRequest> WithAccessToken(const TOptional<FString> AccessToken);
        TSharedPtr<FSetLevelSyncRequest> WithExperienceName(const TOptional<FString> ExperienceName);
        TSharedPtr<FSetLevelSyncRequest> WithPropertyIds(
            const TSharedPtr<TArray<FString>> PropertyIds);
        TSharedPtr<FSetLevelSyncRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetAccessToken() const;
        TOptional<FString> GetExperienceName() const;
        TSharedPtr<TArray<FString>> GetPropertyIds() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FSetLevelSyncRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSetLevelSyncRequest> FSetLevelSyncRequestPtr;
}