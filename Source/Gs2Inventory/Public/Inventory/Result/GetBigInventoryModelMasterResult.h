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
#include "../Model/BigInventoryModelMaster.h"

namespace Gs2::Inventory::Result
{
    class GS2INVENTORY_API FGetBigInventoryModelMasterResult final : public TSharedFromThis<FGetBigInventoryModelMasterResult>
    {
        TSharedPtr<Model::FBigInventoryModelMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetBigInventoryModelMasterResult();
        FGetBigInventoryModelMasterResult(
            const FGetBigInventoryModelMasterResult& From
        );
        ~FGetBigInventoryModelMasterResult() = default;

        TSharedPtr<FGetBigInventoryModelMasterResult> WithItem(const TSharedPtr<Model::FBigInventoryModelMaster> Item);
        TSharedPtr<FGetBigInventoryModelMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FBigInventoryModelMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetBigInventoryModelMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetBigInventoryModelMasterResult, ESPMode::ThreadSafe> FGetBigInventoryModelMasterResultPtr;
}