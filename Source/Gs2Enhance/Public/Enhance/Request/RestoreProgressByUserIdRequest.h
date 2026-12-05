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
#include "../Model/Progress.h"

namespace Gs2::Enhance::Request
{
    class FRestoreProgressByUserIdRequest;

    class GS2ENHANCE_API FRestoreProgressByUserIdRequest final : public TSharedFromThis<FRestoreProgressByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TSharedPtr<Model::FProgress> ProgressValue;
        TOptional<FString> TimeOffsetTokenValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FRestoreProgressByUserIdRequest();
        FRestoreProgressByUserIdRequest(
            const FRestoreProgressByUserIdRequest& From
        );
        ~FRestoreProgressByUserIdRequest() = default;

        TSharedPtr<FRestoreProgressByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FRestoreProgressByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FRestoreProgressByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FRestoreProgressByUserIdRequest> WithProgress(const TSharedPtr<Model::FProgress> Progress);
        TSharedPtr<FRestoreProgressByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);
        TSharedPtr<FRestoreProgressByUserIdRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TSharedPtr<Model::FProgress> GetProgress() const;
        TOptional<FString> GetTimeOffsetToken() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FRestoreProgressByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FRestoreProgressByUserIdRequest> FRestoreProgressByUserIdRequestPtr;
}