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
#include "../Model/CurrentStaminaMaster.h"

namespace Gs2::Stamina::Result
{
    class GS2STAMINA_API FUpdateCurrentStaminaMasterResult final : public TSharedFromThis<FUpdateCurrentStaminaMasterResult>
    {
        TSharedPtr<Model::FCurrentStaminaMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateCurrentStaminaMasterResult();
        FUpdateCurrentStaminaMasterResult(
            const FUpdateCurrentStaminaMasterResult& From
        );
        ~FUpdateCurrentStaminaMasterResult() = default;

        TSharedPtr<FUpdateCurrentStaminaMasterResult> WithItem(const TSharedPtr<Model::FCurrentStaminaMaster> Item);
        TSharedPtr<FUpdateCurrentStaminaMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentStaminaMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateCurrentStaminaMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCurrentStaminaMasterResult, ESPMode::ThreadSafe> FUpdateCurrentStaminaMasterResultPtr;
}