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
#include "../Model/MaintenanceModelMaster.h"

namespace Gs2::Version::Result
{
    class GS2VERSION_API FCreateMaintenanceModelMasterResult final : public TSharedFromThis<FCreateMaintenanceModelMasterResult>
    {
        TSharedPtr<Model::FMaintenanceModelMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FCreateMaintenanceModelMasterResult();
        FCreateMaintenanceModelMasterResult(
            const FCreateMaintenanceModelMasterResult& From
        );
        ~FCreateMaintenanceModelMasterResult() = default;

        TSharedPtr<FCreateMaintenanceModelMasterResult> WithItem(const TSharedPtr<Model::FMaintenanceModelMaster> Item);
        TSharedPtr<FCreateMaintenanceModelMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FMaintenanceModelMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FCreateMaintenanceModelMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FCreateMaintenanceModelMasterResult, ESPMode::ThreadSafe> FCreateMaintenanceModelMasterResultPtr;
}