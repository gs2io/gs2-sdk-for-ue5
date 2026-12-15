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

#include "Stamina/Result/RecoverStaminaByRateByStampSheetResult.h"

namespace Gs2::Stamina::Result
{
    FRecoverStaminaByRateByStampSheetResult::FRecoverStaminaByRateByStampSheetResult():
        ItemValue(nullptr),
        StaminaModelValue(nullptr),
        RecoverValueValue(TOptional<int32>()),
        OverflowValueValue(TOptional<int32>()),
        MetadataValue(nullptr)
    {
    }

    FRecoverStaminaByRateByStampSheetResult::FRecoverStaminaByRateByStampSheetResult(
        const FRecoverStaminaByRateByStampSheetResult& From
    ):
        ItemValue(From.ItemValue),
        StaminaModelValue(From.StaminaModelValue),
        RecoverValueValue(From.RecoverValueValue),
        OverflowValueValue(From.OverflowValueValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FRecoverStaminaByRateByStampSheetResult> FRecoverStaminaByRateByStampSheetResult::WithItem(
        const TSharedPtr<Model::FStamina> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FRecoverStaminaByRateByStampSheetResult> FRecoverStaminaByRateByStampSheetResult::WithStaminaModel(
        const TSharedPtr<Model::FStaminaModel> StaminaModel
    )
    {
        this->StaminaModelValue = StaminaModel;
        return SharedThis(this);
    }

    TSharedPtr<FRecoverStaminaByRateByStampSheetResult> FRecoverStaminaByRateByStampSheetResult::WithRecoverValue(
        const TOptional<int32> RecoverValue
    )
    {
        this->RecoverValueValue = RecoverValue;
        return SharedThis(this);
    }

    TSharedPtr<FRecoverStaminaByRateByStampSheetResult> FRecoverStaminaByRateByStampSheetResult::WithOverflowValue(
        const TOptional<int32> OverflowValue
    )
    {
        this->OverflowValueValue = OverflowValue;
        return SharedThis(this);
    }

    TSharedPtr<FRecoverStaminaByRateByStampSheetResult> FRecoverStaminaByRateByStampSheetResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FStamina> FRecoverStaminaByRateByStampSheetResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<Model::FStaminaModel> FRecoverStaminaByRateByStampSheetResult::GetStaminaModel() const
    {
        if (!StaminaModelValue.IsValid())
        {
            return nullptr;
        }
        return StaminaModelValue;
    }

    TOptional<int32> FRecoverStaminaByRateByStampSheetResult::GetRecoverValue() const
    {
        return RecoverValueValue;
    }

    FString FRecoverStaminaByRateByStampSheetResult::GetRecoverValueString() const
    {
        if (!RecoverValueValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), RecoverValueValue.GetValue());
    }

    TOptional<int32> FRecoverStaminaByRateByStampSheetResult::GetOverflowValue() const
    {
        return OverflowValueValue;
    }

    FString FRecoverStaminaByRateByStampSheetResult::GetOverflowValueString() const
    {
        if (!OverflowValueValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), OverflowValueValue.GetValue());
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FRecoverStaminaByRateByStampSheetResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FRecoverStaminaByRateByStampSheetResult> FRecoverStaminaByRateByStampSheetResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FRecoverStaminaByRateByStampSheetResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FStaminaPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FStamina::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithStaminaModel(Data->HasField(ANSI_TO_TCHAR("staminaModel")) ? [Data]() -> Model::FStaminaModelPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("staminaModel")))
                    {
                        return nullptr;
                    }
                    return Model::FStaminaModel::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("staminaModel")));
                 }() : nullptr)
            ->WithRecoverValue(Data->HasField(ANSI_TO_TCHAR("recoverValue")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("recoverValue"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithOverflowValue(Data->HasField(ANSI_TO_TCHAR("overflowValue")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("overflowValue"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FRecoverStaminaByRateByStampSheetResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (StaminaModelValue != nullptr && StaminaModelValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("staminaModel"), StaminaModelValue->ToJson());
        }
        if (RecoverValueValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("recoverValue"), RecoverValueValue.GetValue());
        }
        if (OverflowValueValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("overflowValue"), OverflowValueValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}