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
#include "../Model/FacetModel.h"

namespace Gs2::Log::Result
{
    class GS2LOG_API FDeleteFacetModelResult final : public TSharedFromThis<FDeleteFacetModelResult>
    {
        TSharedPtr<Model::FFacetModel> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteFacetModelResult();
        FDeleteFacetModelResult(
            const FDeleteFacetModelResult& From
        );
        ~FDeleteFacetModelResult() = default;

        TSharedPtr<FDeleteFacetModelResult> WithItem(const TSharedPtr<Model::FFacetModel> Item);
        TSharedPtr<FDeleteFacetModelResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FFacetModel> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteFacetModelResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteFacetModelResult, ESPMode::ThreadSafe> FDeleteFacetModelResultPtr;
}