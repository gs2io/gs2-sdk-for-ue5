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
#include "../Model/ItemModel.h"

namespace Gs2::Inventory::Result
{
    class GS2INVENTORY_API FGetItemModelResult final : public TSharedFromThis<FGetItemModelResult>
    {
        TSharedPtr<Model::FItemModel> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetItemModelResult();
        FGetItemModelResult(
            const FGetItemModelResult& From
        );
        ~FGetItemModelResult() = default;

        TSharedPtr<FGetItemModelResult> WithItem(const TSharedPtr<Model::FItemModel> Item);
        TSharedPtr<FGetItemModelResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FItemModel> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetItemModelResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetItemModelResult, ESPMode::ThreadSafe> FGetItemModelResultPtr;
}