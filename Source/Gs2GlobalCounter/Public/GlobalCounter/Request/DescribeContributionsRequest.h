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
    class FDescribeContributionsRequest;

    class GS2GLOBALCOUNTER_API FDescribeContributionsRequest final : public TSharedFromThis<FDescribeContributionsRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> AccessTokenValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> PageTokenValue;
        TOptional<int32> LimitValue;
        
    public:
        
        FDescribeContributionsRequest();
        FDescribeContributionsRequest(
            const FDescribeContributionsRequest& From
        );
        ~FDescribeContributionsRequest() = default;

        TSharedPtr<FDescribeContributionsRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FDescribeContributionsRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FDescribeContributionsRequest> WithAccessToken(const TOptional<FString> AccessToken);
        TSharedPtr<FDescribeContributionsRequest> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FDescribeContributionsRequest> WithPageToken(const TOptional<FString> PageToken);
        TSharedPtr<FDescribeContributionsRequest> WithLimit(const TOptional<int32> Limit);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetAccessToken() const;
        TOptional<FString> GetCounterName() const;
        TOptional<FString> GetPageToken() const;
        TOptional<int32> GetLimit() const;
        FString GetLimitString() const;

        static TSharedPtr<FDescribeContributionsRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeContributionsRequest> FDescribeContributionsRequestPtr;
}