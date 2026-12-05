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
#include "Core/Gs2Object.h"

namespace Gs2::Log::Model
{
    class GS2LOG_API FResourceFlowNode final : public FGs2Object, public TSharedFromThis<FResourceFlowNode>
    {
        TOptional<int32> ColumnValue;
        TOptional<FString> KindValue;
        TOptional<FString> KeyValue;

    public:
        FResourceFlowNode();
        FResourceFlowNode(
            const FResourceFlowNode& From
        );
        virtual ~FResourceFlowNode() override = default;

        TSharedPtr<FResourceFlowNode> WithColumn(const TOptional<int32> Column);
        TSharedPtr<FResourceFlowNode> WithKind(const TOptional<FString> Kind);
        TSharedPtr<FResourceFlowNode> WithKey(const TOptional<FString> Key);

        TOptional<int32> GetColumn() const;
        FString GetColumnString() const;
        TOptional<FString> GetKind() const;
        TOptional<FString> GetKey() const;


        static TSharedPtr<FResourceFlowNode> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FResourceFlowNode, ESPMode::ThreadSafe> FResourceFlowNodePtr;
}