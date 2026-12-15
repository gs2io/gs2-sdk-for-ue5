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
    class GS2FORMATION_API FSetPropertyFormWithVerifyResult final : public TSharedFromThis<FSetPropertyFormWithVerifyResult>
    {
        TSharedPtr<Model::FPropertyForm> ItemValue;
        TSharedPtr<Model::FPropertyFormModel> ProeprtyFormModelValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FSetPropertyFormWithVerifyResult();
        FSetPropertyFormWithVerifyResult(
            const FSetPropertyFormWithVerifyResult& From
        );
        ~FSetPropertyFormWithVerifyResult() = default;

        TSharedPtr<FSetPropertyFormWithVerifyResult> WithItem(const TSharedPtr<Model::FPropertyForm> Item);
        TSharedPtr<FSetPropertyFormWithVerifyResult> WithProeprtyFormModel(const TSharedPtr<Model::FPropertyFormModel> ProeprtyFormModel);
        TSharedPtr<FSetPropertyFormWithVerifyResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FPropertyForm> GetItem() const;
        TSharedPtr<Model::FPropertyFormModel> GetProeprtyFormModel() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FSetPropertyFormWithVerifyResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSetPropertyFormWithVerifyResult, ESPMode::ThreadSafe> FSetPropertyFormWithVerifyResultPtr;
}