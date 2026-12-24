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

namespace Gs2::SkillTree::Request
{
    class FMarkResetByUserIdRequest;

    class GS2SKILLTREE_API FMarkResetByUserIdRequest final : public TSharedFromThis<FMarkResetByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> PropertyIdValue;
        TOptional<int64> ExpectedRevisionValue;
        TOptional<FString> TimeOffsetTokenValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FMarkResetByUserIdRequest();
        FMarkResetByUserIdRequest(
            const FMarkResetByUserIdRequest& From
        );
        ~FMarkResetByUserIdRequest() = default;

        TSharedPtr<FMarkResetByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FMarkResetByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FMarkResetByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FMarkResetByUserIdRequest> WithPropertyId(const TOptional<FString> PropertyId);
        TSharedPtr<FMarkResetByUserIdRequest> WithExpectedRevision(const TOptional<int64> ExpectedRevision);
        TSharedPtr<FMarkResetByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);
        TSharedPtr<FMarkResetByUserIdRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TOptional<FString> GetPropertyId() const;
        TOptional<int64> GetExpectedRevision() const;
        FString GetExpectedRevisionString() const;
        TOptional<FString> GetTimeOffsetToken() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FMarkResetByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FMarkResetByUserIdRequest> FMarkResetByUserIdRequestPtr;
}