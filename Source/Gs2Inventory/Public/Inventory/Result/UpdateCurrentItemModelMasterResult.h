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
#include "../Model/CurrentItemModelMaster.h"

namespace Gs2::Inventory::Result
{
    class GS2INVENTORY_API FUpdateCurrentItemModelMasterResult final : public TSharedFromThis<FUpdateCurrentItemModelMasterResult>
    {
        TSharedPtr<Model::FCurrentItemModelMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateCurrentItemModelMasterResult();
        FUpdateCurrentItemModelMasterResult(
            const FUpdateCurrentItemModelMasterResult& From
        );
        ~FUpdateCurrentItemModelMasterResult() = default;

        TSharedPtr<FUpdateCurrentItemModelMasterResult> WithItem(const TSharedPtr<Model::FCurrentItemModelMaster> Item);
        TSharedPtr<FUpdateCurrentItemModelMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentItemModelMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateCurrentItemModelMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCurrentItemModelMasterResult, ESPMode::ThreadSafe> FUpdateCurrentItemModelMasterResultPtr;
}