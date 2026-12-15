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
#include "../Model/GlobalRankingModel.h"

namespace Gs2::Ranking2::Result
{
    class GS2RANKING2_API FDescribeGlobalRankingModelsResult final : public TSharedFromThis<FDescribeGlobalRankingModelsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FGlobalRankingModel>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeGlobalRankingModelsResult();
        FDescribeGlobalRankingModelsResult(
            const FDescribeGlobalRankingModelsResult& From
        );
        ~FDescribeGlobalRankingModelsResult() = default;

        TSharedPtr<FDescribeGlobalRankingModelsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FGlobalRankingModel>>> Items);
        TSharedPtr<FDescribeGlobalRankingModelsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FGlobalRankingModel>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeGlobalRankingModelsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeGlobalRankingModelsResult, ESPMode::ThreadSafe> FDescribeGlobalRankingModelsResultPtr;
}