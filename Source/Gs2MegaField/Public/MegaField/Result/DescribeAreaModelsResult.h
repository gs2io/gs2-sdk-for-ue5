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
#include "../Model/AreaModel.h"

namespace Gs2::MegaField::Result
{
    class GS2MEGAFIELD_API FDescribeAreaModelsResult final : public TSharedFromThis<FDescribeAreaModelsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FAreaModel>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeAreaModelsResult();
        FDescribeAreaModelsResult(
            const FDescribeAreaModelsResult& From
        );
        ~FDescribeAreaModelsResult() = default;

        TSharedPtr<FDescribeAreaModelsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FAreaModel>>> Items);
        TSharedPtr<FDescribeAreaModelsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FAreaModel>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeAreaModelsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeAreaModelsResult, ESPMode::ThreadSafe> FDescribeAreaModelsResultPtr;
}