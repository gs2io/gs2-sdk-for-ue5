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

namespace Gs2::GlobalCounter::Request
{
    class FDecreaseByUserIdRequest;

    class GS2GLOBALCOUNTER_API FDecreaseByUserIdRequest final : public TSharedFromThis<FDecreaseByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> TargetIdValue;
        TOptional<int64> ValueValue;
        TOptional<FString> TimeOffsetTokenValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FDecreaseByUserIdRequest();
        FDecreaseByUserIdRequest(
            const FDecreaseByUserIdRequest& From
        );
        ~FDecreaseByUserIdRequest() = default;

        TSharedPtr<FDecreaseByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FDecreaseByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FDecreaseByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FDecreaseByUserIdRequest> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FDecreaseByUserIdRequest> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FDecreaseByUserIdRequest> WithValue(const TOptional<int64> Value);
        TSharedPtr<FDecreaseByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);
        TSharedPtr<FDecreaseByUserIdRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TOptional<FString> GetCounterName() const;
        TOptional<FString> GetTargetId() const;
        TOptional<int64> GetValue() const;
        FString GetValueString() const;
        TOptional<FString> GetTimeOffsetToken() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FDecreaseByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDecreaseByUserIdRequest> FDecreaseByUserIdRequestPtr;
}