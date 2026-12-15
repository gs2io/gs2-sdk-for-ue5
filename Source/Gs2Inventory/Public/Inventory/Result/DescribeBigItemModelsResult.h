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
#include "../Model/BigItemModel.h"

namespace Gs2::Inventory::Result
{
    class GS2INVENTORY_API FDescribeBigItemModelsResult final : public TSharedFromThis<FDescribeBigItemModelsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FBigItemModel>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeBigItemModelsResult();
        FDescribeBigItemModelsResult(
            const FDescribeBigItemModelsResult& From
        );
        ~FDescribeBigItemModelsResult() = default;

        TSharedPtr<FDescribeBigItemModelsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FBigItemModel>>> Items);
        TSharedPtr<FDescribeBigItemModelsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FBigItemModel>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeBigItemModelsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeBigItemModelsResult, ESPMode::ThreadSafe> FDescribeBigItemModelsResultPtr;
}