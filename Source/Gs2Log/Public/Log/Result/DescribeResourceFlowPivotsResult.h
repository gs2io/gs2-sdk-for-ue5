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
#include "Core/Model/ResultMetadata.h"
#include "../Model/ResourceFlowPivot.h"

namespace Gs2::Log::Result
{
    class GS2LOG_API FDescribeResourceFlowPivotsResult final : public TSharedFromThis<FDescribeResourceFlowPivotsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowPivot>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeResourceFlowPivotsResult();
        FDescribeResourceFlowPivotsResult(
            const FDescribeResourceFlowPivotsResult& From
        );
        ~FDescribeResourceFlowPivotsResult() = default;

        TSharedPtr<FDescribeResourceFlowPivotsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowPivot>>> Items);
        TSharedPtr<FDescribeResourceFlowPivotsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowPivot>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeResourceFlowPivotsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeResourceFlowPivotsResult, ESPMode::ThreadSafe> FDescribeResourceFlowPivotsResultPtr;
}