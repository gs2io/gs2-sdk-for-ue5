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
    class GS2STAMINA_API FRecoverStaminaByRateByUserIdResult final : public TSharedFromThis<FRecoverStaminaByRateByUserIdResult>
    {
        TSharedPtr<Model::FStamina> ItemValue;
        TSharedPtr<Model::FStaminaModel> StaminaModelValue;
        TOptional<int32> RecoverValueValue;
        TOptional<int32> OverflowValueValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FRecoverStaminaByRateByUserIdResult();
        FRecoverStaminaByRateByUserIdResult(
            const FRecoverStaminaByRateByUserIdResult& From
        );
        ~FRecoverStaminaByRateByUserIdResult() = default;

        TSharedPtr<FRecoverStaminaByRateByUserIdResult> WithItem(const TSharedPtr<Model::FStamina> Item);
        TSharedPtr<FRecoverStaminaByRateByUserIdResult> WithStaminaModel(const TSharedPtr<Model::FStaminaModel> StaminaModel);
        TSharedPtr<FRecoverStaminaByRateByUserIdResult> WithRecoverValue(const TOptional<int32> RecoverValue);
        TSharedPtr<FRecoverStaminaByRateByUserIdResult> WithOverflowValue(const TOptional<int32> OverflowValue);
        TSharedPtr<FRecoverStaminaByRateByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStamina> GetItem() const;
        TSharedPtr<Model::FStaminaModel> GetStaminaModel() const;
        TOptional<int32> GetRecoverValue() const;
        FString GetRecoverValueString() const;
        TOptional<int32> GetOverflowValue() const;
        FString GetOverflowValueString() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FRecoverStaminaByRateByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FRecoverStaminaByRateByUserIdResult, ESPMode::ThreadSafe> FRecoverStaminaByRateByUserIdResultPtr;
}