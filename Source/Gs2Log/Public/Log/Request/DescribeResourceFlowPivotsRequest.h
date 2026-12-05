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

namespace Gs2::Log::Request
{
    class FDescribeResourceFlowPivotsRequest;

    class GS2LOG_API FDescribeResourceFlowPivotsRequest final : public TSharedFromThis<FDescribeResourceFlowPivotsRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<int64> BeginValue;
        TOptional<int64> EndValue;
        
    public:
        
        FDescribeResourceFlowPivotsRequest();
        FDescribeResourceFlowPivotsRequest(
            const FDescribeResourceFlowPivotsRequest& From
        );
        ~FDescribeResourceFlowPivotsRequest() = default;

        TSharedPtr<FDescribeResourceFlowPivotsRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FDescribeResourceFlowPivotsRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FDescribeResourceFlowPivotsRequest> WithBegin(const TOptional<int64> Begin);
        TSharedPtr<FDescribeResourceFlowPivotsRequest> WithEnd(const TOptional<int64> End);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<int64> GetBegin() const;
        FString GetBeginString() const;
        TOptional<int64> GetEnd() const;
        FString GetEndString() const;

        static TSharedPtr<FDescribeResourceFlowPivotsRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeResourceFlowPivotsRequest> FDescribeResourceFlowPivotsRequestPtr;
}