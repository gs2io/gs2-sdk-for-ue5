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
    class FVerifyContributionByUserIdRequest;

    class GS2GLOBALCOUNTER_API FVerifyContributionByUserIdRequest final : public TSharedFromThis<FVerifyContributionByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> TargetIdValue;
        TOptional<FString> VerifyTypeValue;
        TOptional<int64> ValueValue;
        TOptional<bool> MultiplyValueSpecifyingQuantityValue;
        TOptional<FString> TimeOffsetTokenValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FVerifyContributionByUserIdRequest();
        FVerifyContributionByUserIdRequest(
            const FVerifyContributionByUserIdRequest& From
        );
        ~FVerifyContributionByUserIdRequest() = default;

        TSharedPtr<FVerifyContributionByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FVerifyContributionByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FVerifyContributionByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FVerifyContributionByUserIdRequest> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FVerifyContributionByUserIdRequest> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FVerifyContributionByUserIdRequest> WithVerifyType(const TOptional<FString> VerifyType);
        TSharedPtr<FVerifyContributionByUserIdRequest> WithValue(const TOptional<int64> Value);
        TSharedPtr<FVerifyContributionByUserIdRequest> WithMultiplyValueSpecifyingQuantity(const TOptional<bool> MultiplyValueSpecifyingQuantity);
        TSharedPtr<FVerifyContributionByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);
        TSharedPtr<FVerifyContributionByUserIdRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TOptional<FString> GetCounterName() const;
        TOptional<FString> GetTargetId() const;
        TOptional<FString> GetVerifyType() const;
        TOptional<int64> GetValue() const;
        FString GetValueString() const;
        TOptional<bool> GetMultiplyValueSpecifyingQuantity() const;
        FString GetMultiplyValueSpecifyingQuantityString() const;
        TOptional<FString> GetTimeOffsetToken() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FVerifyContributionByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FVerifyContributionByUserIdRequest> FVerifyContributionByUserIdRequestPtr;
}