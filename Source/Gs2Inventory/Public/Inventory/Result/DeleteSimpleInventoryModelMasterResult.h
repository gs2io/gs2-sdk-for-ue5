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
#include "../Model/SimpleInventoryModelMaster.h"

namespace Gs2::Inventory::Result
{
    class GS2INVENTORY_API FDeleteSimpleInventoryModelMasterResult final : public TSharedFromThis<FDeleteSimpleInventoryModelMasterResult>
    {
        TSharedPtr<Model::FSimpleInventoryModelMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteSimpleInventoryModelMasterResult();
        FDeleteSimpleInventoryModelMasterResult(
            const FDeleteSimpleInventoryModelMasterResult& From
        );
        ~FDeleteSimpleInventoryModelMasterResult() = default;

        TSharedPtr<FDeleteSimpleInventoryModelMasterResult> WithItem(const TSharedPtr<Model::FSimpleInventoryModelMaster> Item);
        TSharedPtr<FDeleteSimpleInventoryModelMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FSimpleInventoryModelMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteSimpleInventoryModelMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteSimpleInventoryModelMasterResult, ESPMode::ThreadSafe> FDeleteSimpleInventoryModelMasterResultPtr;
}