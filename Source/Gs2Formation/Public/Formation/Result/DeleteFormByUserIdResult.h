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
#include "../Model/Form.h"
#include "../Model/Mold.h"
#include "../Model/MoldModel.h"
#include "../Model/FormModel.h"

namespace Gs2::Formation::Result
{
    class GS2FORMATION_API FDeleteFormByUserIdResult final : public TSharedFromThis<FDeleteFormByUserIdResult>
    {
        TSharedPtr<Model::FForm> ItemValue;
        TSharedPtr<Model::FMold> MoldValue;
        TSharedPtr<Model::FMoldModel> MoldModelValue;
        TSharedPtr<Model::FFormModel> FormModelValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteFormByUserIdResult();
        FDeleteFormByUserIdResult(
            const FDeleteFormByUserIdResult& From
        );
        ~FDeleteFormByUserIdResult() = default;

        TSharedPtr<FDeleteFormByUserIdResult> WithItem(const TSharedPtr<Model::FForm> Item);
        TSharedPtr<FDeleteFormByUserIdResult> WithMold(const TSharedPtr<Model::FMold> Mold);
        TSharedPtr<FDeleteFormByUserIdResult> WithMoldModel(const TSharedPtr<Model::FMoldModel> MoldModel);
        TSharedPtr<FDeleteFormByUserIdResult> WithFormModel(const TSharedPtr<Model::FFormModel> FormModel);
        TSharedPtr<FDeleteFormByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FForm> GetItem() const;
        TSharedPtr<Model::FMold> GetMold() const;
        TSharedPtr<Model::FMoldModel> GetMoldModel() const;
        TSharedPtr<Model::FFormModel> GetFormModel() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteFormByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteFormByUserIdResult, ESPMode::ThreadSafe> FDeleteFormByUserIdResultPtr;
}