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

#include "Inbox/Result/DescribeGlobalMessagesResult.h"

namespace Gs2::Inbox::Result
{
    FDescribeGlobalMessagesResult::FDescribeGlobalMessagesResult():
        ItemsValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FDescribeGlobalMessagesResult::FDescribeGlobalMessagesResult(
        const FDescribeGlobalMessagesResult& From
    ):
        ItemsValue(From.ItemsValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FDescribeGlobalMessagesResult> FDescribeGlobalMessagesResult::WithItems(
        const TSharedPtr<TArray<TSharedPtr<Model::FGlobalMessage>>> Items
    )
    {
        this->ItemsValue = Items;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeGlobalMessagesResult> FDescribeGlobalMessagesResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<TArray<TSharedPtr<Model::FGlobalMessage>>> FDescribeGlobalMessagesResult::GetItems() const
    {
        if (!ItemsValue.IsValid())
        {
            return nullptr;
        }
        return ItemsValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FDescribeGlobalMessagesResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FDescribeGlobalMessagesResult> FDescribeGlobalMessagesResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FDescribeGlobalMessagesResult>()
            ->WithItems(Data->HasField(ANSI_TO_TCHAR("items")) ? [Data]() -> TSharedPtr<TArray<Model::FGlobalMessagePtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("items")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FGlobalMessagePtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("items")))
                    {
                        v->Add(Model::FGlobalMessage::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FDescribeGlobalMessagesResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemsValue != nullptr && ItemsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *ItemsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("items"), v);
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}