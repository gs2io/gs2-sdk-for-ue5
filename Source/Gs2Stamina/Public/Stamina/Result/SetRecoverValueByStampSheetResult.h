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
#include "../Model/Stamina.h"
#include "../Model/StaminaModel.h"

namespace Gs2::Stamina::Result
{
    class GS2STAMINA_API FSetRecoverValueByStampSheetResult final : public TSharedFromThis<FSetRecoverValueByStampSheetResult>
    {
        TSharedPtr<Model::FStamina> ItemValue;
        TSharedPtr<Model::FStamina> OldValue;
        TSharedPtr<Model::FStaminaModel> StaminaModelValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FSetRecoverValueByStampSheetResult();
        FSetRecoverValueByStampSheetResult(
            const FSetRecoverValueByStampSheetResult& From
        );
        ~FSetRecoverValueByStampSheetResult() = default;

        TSharedPtr<FSetRecoverValueByStampSheetResult> WithItem(const TSharedPtr<Model::FStamina> Item);
        TSharedPtr<FSetRecoverValueByStampSheetResult> WithOld(const TSharedPtr<Model::FStamina> Old);
        TSharedPtr<FSetRecoverValueByStampSheetResult> WithStaminaModel(const TSharedPtr<Model::FStaminaModel> StaminaModel);
        TSharedPtr<FSetRecoverValueByStampSheetResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStamina> GetItem() const;
        TSharedPtr<Model::FStamina> GetOld() const;
        TSharedPtr<Model::FStaminaModel> GetStaminaModel() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FSetRecoverValueByStampSheetResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSetRecoverValueByStampSheetResult, ESPMode::ThreadSafe> FSetRecoverValueByStampSheetResultPtr;
}