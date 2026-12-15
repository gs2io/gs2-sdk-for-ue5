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
#include "../Model/PropertyForm.h"
#include "../Model/PropertyFormModel.h"

namespace Gs2::Formation::Result
{
    class GS2FORMATION_API FSetPropertyFormByUserIdResult final : public TSharedFromThis<FSetPropertyFormByUserIdResult>
    {
        TSharedPtr<Model::FPropertyForm> ItemValue;
        TSharedPtr<Model::FPropertyFormModel> PropertyFormModelValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FSetPropertyFormByUserIdResult();
        FSetPropertyFormByUserIdResult(
            const FSetPropertyFormByUserIdResult& From
        );
        ~FSetPropertyFormByUserIdResult() = default;

        TSharedPtr<FSetPropertyFormByUserIdResult> WithItem(const TSharedPtr<Model::FPropertyForm> Item);
        TSharedPtr<FSetPropertyFormByUserIdResult> WithPropertyFormModel(const TSharedPtr<Model::FPropertyFormModel> PropertyFormModel);
        TSharedPtr<FSetPropertyFormByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FPropertyForm> GetItem() const;
        TSharedPtr<Model::FPropertyFormModel> GetPropertyFormModel() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FSetPropertyFormByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSetPropertyFormByUserIdResult, ESPMode::ThreadSafe> FSetPropertyFormByUserIdResultPtr;
}