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
    class FQueryResourceFlowRequest;

    class GS2LOG_API FQueryResourceFlowRequest final : public TSharedFromThis<FQueryResourceFlowRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<int64> BeginValue;
        TOptional<int64> EndValue;
        TOptional<FString> PivotTypeValue;
        TOptional<FString> PivotKeyValue;
        TOptional<int32> MaxNodesPerColumnValue;
        
    public:
        
        FQueryResourceFlowRequest();
        FQueryResourceFlowRequest(
            const FQueryResourceFlowRequest& From
        );
        ~FQueryResourceFlowRequest() = default;

        TSharedPtr<FQueryResourceFlowRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FQueryResourceFlowRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FQueryResourceFlowRequest> WithBegin(const TOptional<int64> Begin);
        TSharedPtr<FQueryResourceFlowRequest> WithEnd(const TOptional<int64> End);
        TSharedPtr<FQueryResourceFlowRequest> WithPivotType(const TOptional<FString> PivotType);
        TSharedPtr<FQueryResourceFlowRequest> WithPivotKey(const TOptional<FString> PivotKey);
        TSharedPtr<FQueryResourceFlowRequest> WithMaxNodesPerColumn(const TOptional<int32> MaxNodesPerColumn);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<int64> GetBegin() const;
        FString GetBeginString() const;
        TOptional<int64> GetEnd() const;
        FString GetEndString() const;
        TOptional<FString> GetPivotType() const;
        TOptional<FString> GetPivotKey() const;
        TOptional<int32> GetMaxNodesPerColumn() const;
        FString GetMaxNodesPerColumnString() const;

        static TSharedPtr<FQueryResourceFlowRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FQueryResourceFlowRequest> FQueryResourceFlowRequestPtr;
}