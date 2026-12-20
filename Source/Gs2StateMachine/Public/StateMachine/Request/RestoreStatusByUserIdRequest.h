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
#include "../Model/Status.h"

namespace Gs2::StateMachine::Request
{
    class FRestoreStatusByUserIdRequest;

    class GS2STATEMACHINE_API FRestoreStatusByUserIdRequest final : public TSharedFromThis<FRestoreStatusByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TSharedPtr<Model::FStatus> StatusValue;
        TOptional<int64> TtlAtValue;
        TOptional<FString> TimeOffsetTokenValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FRestoreStatusByUserIdRequest();
        FRestoreStatusByUserIdRequest(
            const FRestoreStatusByUserIdRequest& From
        );
        ~FRestoreStatusByUserIdRequest() = default;

        TSharedPtr<FRestoreStatusByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FRestoreStatusByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FRestoreStatusByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FRestoreStatusByUserIdRequest> WithStatus(const TSharedPtr<Model::FStatus> Status);
        TSharedPtr<FRestoreStatusByUserIdRequest> WithTtlAt(const TOptional<int64> TtlAt);
        TSharedPtr<FRestoreStatusByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);
        TSharedPtr<FRestoreStatusByUserIdRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TSharedPtr<Model::FStatus> GetStatus() const;
        TOptional<int64> GetTtlAt() const;
        FString GetTtlAtString() const;
        TOptional<FString> GetTimeOffsetToken() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FRestoreStatusByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FRestoreStatusByUserIdRequest> FRestoreStatusByUserIdRequestPtr;
}