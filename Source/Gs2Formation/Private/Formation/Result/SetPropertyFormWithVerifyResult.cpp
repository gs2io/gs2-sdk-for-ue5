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

#include "Formation/Result/SetPropertyFormWithVerifyResult.h"

namespace Gs2::Formation::Result
{
    FSetPropertyFormWithVerifyResult::FSetPropertyFormWithVerifyResult():
        ItemValue(nullptr),
        ProeprtyFormModelValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FSetPropertyFormWithVerifyResult::FSetPropertyFormWithVerifyResult(
        const FSetPropertyFormWithVerifyResult& From
    ):
        ItemValue(From.ItemValue),
        ProeprtyFormModelValue(From.ProeprtyFormModelValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FSetPropertyFormWithVerifyResult> FSetPropertyFormWithVerifyResult::WithItem(
        const TSharedPtr<Model::FPropertyForm> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FSetPropertyFormWithVerifyResult> FSetPropertyFormWithVerifyResult::WithProeprtyFormModel(
        const TSharedPtr<Model::FPropertyFormModel> ProeprtyFormModel
    )
    {
        this->ProeprtyFormModelValue = ProeprtyFormModel;
        return SharedThis(this);
    }

    TSharedPtr<FSetPropertyFormWithVerifyResult> FSetPropertyFormWithVerifyResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FPropertyForm> FSetPropertyFormWithVerifyResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<Model::FPropertyFormModel> FSetPropertyFormWithVerifyResult::GetProeprtyFormModel() const
    {
        if (!ProeprtyFormModelValue.IsValid())
        {
            return nullptr;
        }
        return ProeprtyFormModelValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FSetPropertyFormWithVerifyResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FSetPropertyFormWithVerifyResult> FSetPropertyFormWithVerifyResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FSetPropertyFormWithVerifyResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FPropertyFormPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FPropertyForm::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithProeprtyFormModel(Data->HasField(ANSI_TO_TCHAR("proeprtyFormModel")) ? [Data]() -> Model::FPropertyFormModelPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("proeprtyFormModel")))
                    {
                        return nullptr;
                    }
                    return Model::FPropertyFormModel::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("proeprtyFormModel")));
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FSetPropertyFormWithVerifyResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (ProeprtyFormModelValue != nullptr && ProeprtyFormModelValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("proeprtyFormModel"), ProeprtyFormModelValue->ToJson());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}