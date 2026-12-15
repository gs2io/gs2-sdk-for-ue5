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
#include "../Model/StaminaModelMaster.h"

namespace Gs2::Stamina::Result
{
    class GS2STAMINA_API FUpdateStaminaModelMasterResult final : public TSharedFromThis<FUpdateStaminaModelMasterResult>
    {
        TSharedPtr<Model::FStaminaModelMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateStaminaModelMasterResult();
        FUpdateStaminaModelMasterResult(
            const FUpdateStaminaModelMasterResult& From
        );
        ~FUpdateStaminaModelMasterResult() = default;

        TSharedPtr<FUpdateStaminaModelMasterResult> WithItem(const TSharedPtr<Model::FStaminaModelMaster> Item);
        TSharedPtr<FUpdateStaminaModelMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStaminaModelMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateStaminaModelMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateStaminaModelMasterResult, ESPMode::ThreadSafe> FUpdateStaminaModelMasterResultPtr;
}