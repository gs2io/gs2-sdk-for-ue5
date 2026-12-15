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

#include "Inventory/Result/GetSimpleItemWithSignatureByUserIdResult.h"

namespace Gs2::Inventory::Result
{
    FGetSimpleItemWithSignatureByUserIdResult::FGetSimpleItemWithSignatureByUserIdResult():
        ItemValue(nullptr),
        SimpleItemModelValue(nullptr),
        BodyValue(TOptional<FString>()),
        SignatureValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FGetSimpleItemWithSignatureByUserIdResult::FGetSimpleItemWithSignatureByUserIdResult(
        const FGetSimpleItemWithSignatureByUserIdResult& From
    ):
        ItemValue(From.ItemValue),
        SimpleItemModelValue(From.SimpleItemModelValue),
        BodyValue(From.BodyValue),
        SignatureValue(From.SignatureValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FGetSimpleItemWithSignatureByUserIdResult> FGetSimpleItemWithSignatureByUserIdResult::WithItem(
        const TSharedPtr<Model::FSimpleItem> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FGetSimpleItemWithSignatureByUserIdResult> FGetSimpleItemWithSignatureByUserIdResult::WithSimpleItemModel(
        const TSharedPtr<Model::FSimpleItemModel> SimpleItemModel
    )
    {
        this->SimpleItemModelValue = SimpleItemModel;
        return SharedThis(this);
    }

    TSharedPtr<FGetSimpleItemWithSignatureByUserIdResult> FGetSimpleItemWithSignatureByUserIdResult::WithBody(
        const TOptional<FString> Body
    )
    {
        this->BodyValue = Body;
        return SharedThis(this);
    }

    TSharedPtr<FGetSimpleItemWithSignatureByUserIdResult> FGetSimpleItemWithSignatureByUserIdResult::WithSignature(
        const TOptional<FString> Signature
    )
    {
        this->SignatureValue = Signature;
        return SharedThis(this);
    }

    TSharedPtr<FGetSimpleItemWithSignatureByUserIdResult> FGetSimpleItemWithSignatureByUserIdResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FSimpleItem> FGetSimpleItemWithSignatureByUserIdResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<Model::FSimpleItemModel> FGetSimpleItemWithSignatureByUserIdResult::GetSimpleItemModel() const
    {
        if (!SimpleItemModelValue.IsValid())
        {
            return nullptr;
        }
        return SimpleItemModelValue;
    }

    TOptional<FString> FGetSimpleItemWithSignatureByUserIdResult::GetBody() const
    {
        return BodyValue;
    }

    TOptional<FString> FGetSimpleItemWithSignatureByUserIdResult::GetSignature() const
    {
        return SignatureValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FGetSimpleItemWithSignatureByUserIdResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FGetSimpleItemWithSignatureByUserIdResult> FGetSimpleItemWithSignatureByUserIdResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FGetSimpleItemWithSignatureByUserIdResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FSimpleItemPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FSimpleItem::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithSimpleItemModel(Data->HasField(ANSI_TO_TCHAR("simpleItemModel")) ? [Data]() -> Model::FSimpleItemModelPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("simpleItemModel")))
                    {
                        return nullptr;
                    }
                    return Model::FSimpleItemModel::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("simpleItemModel")));
                 }() : nullptr)
            ->WithBody(Data->HasField(ANSI_TO_TCHAR("body")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("body"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithSignature(Data->HasField(ANSI_TO_TCHAR("signature")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("signature"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FGetSimpleItemWithSignatureByUserIdResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (SimpleItemModelValue != nullptr && SimpleItemModelValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("simpleItemModel"), SimpleItemModelValue->ToJson());
        }
        if (BodyValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("body"), BodyValue.GetValue());
        }
        if (SignatureValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("signature"), SignatureValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}