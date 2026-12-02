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
    class FSubLevelSyncCapacityByUserIdRequest;

    class GS2EXPERIENCE_API FSubLevelSyncCapacityByUserIdRequest final : public TSharedFromThis<FSubLevelSyncCapacityByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> ExperienceNameValue;
        TOptional<int32> CapacityValue;
        TOptional<FString> TimeOffsetTokenValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FSubLevelSyncCapacityByUserIdRequest();
        FSubLevelSyncCapacityByUserIdRequest(
            const FSubLevelSyncCapacityByUserIdRequest& From
        );
        ~FSubLevelSyncCapacityByUserIdRequest() = default;

        TSharedPtr<FSubLevelSyncCapacityByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FSubLevelSyncCapacityByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FSubLevelSyncCapacityByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FSubLevelSyncCapacityByUserIdRequest> WithExperienceName(const TOptional<FString> ExperienceName);
        TSharedPtr<FSubLevelSyncCapacityByUserIdRequest> WithCapacity(const TOptional<int32> Capacity);
        TSharedPtr<FSubLevelSyncCapacityByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);
        TSharedPtr<FSubLevelSyncCapacityByUserIdRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TOptional<FString> GetExperienceName() const;
        TOptional<int32> GetCapacity() const;
        FString GetCapacityString() const;
        TOptional<FString> GetTimeOffsetToken() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FSubLevelSyncCapacityByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSubLevelSyncCapacityByUserIdRequest> FSubLevelSyncCapacityByUserIdRequestPtr;
}