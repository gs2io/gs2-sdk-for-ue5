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
#include "../Model/NodeModel.h"

namespace Gs2::SkillTree::Result
{
    class GS2SKILLTREE_API FDescribeNodeModelsResult final : public TSharedFromThis<FDescribeNodeModelsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FNodeModel>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeNodeModelsResult();
        FDescribeNodeModelsResult(
            const FDescribeNodeModelsResult& From
        );
        ~FDescribeNodeModelsResult() = default;

        TSharedPtr<FDescribeNodeModelsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FNodeModel>>> Items);
        TSharedPtr<FDescribeNodeModelsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FNodeModel>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeNodeModelsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeNodeModelsResult, ESPMode::ThreadSafe> FDescribeNodeModelsResultPtr;
}