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

#include "News/Result/DescribeNewsResult.h"

namespace Gs2::News::Result
{
    FDescribeNewsResult::FDescribeNewsResult():
        ItemsValue(nullptr),
        ContentHashValue(TOptional<FString>()),
        TemplateHashValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FDescribeNewsResult::FDescribeNewsResult(
        const FDescribeNewsResult& From
    ):
        ItemsValue(From.ItemsValue),
        ContentHashValue(From.ContentHashValue),
        TemplateHashValue(From.TemplateHashValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FDescribeNewsResult> FDescribeNewsResult::WithItems(
        const TSharedPtr<TArray<TSharedPtr<Model::FNews>>> Items
    )
    {
        this->ItemsValue = Items;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeNewsResult> FDescribeNewsResult::WithContentHash(
        const TOptional<FString> ContentHash
    )
    {
        this->ContentHashValue = ContentHash;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeNewsResult> FDescribeNewsResult::WithTemplateHash(
        const TOptional<FString> TemplateHash
    )
    {
        this->TemplateHashValue = TemplateHash;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeNewsResult> FDescribeNewsResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<TArray<TSharedPtr<Model::FNews>>> FDescribeNewsResult::GetItems() const
    {
        if (!ItemsValue.IsValid())
        {
            return nullptr;
        }
        return ItemsValue;
    }

    TOptional<FString> FDescribeNewsResult::GetContentHash() const
    {
        return ContentHashValue;
    }

    TOptional<FString> FDescribeNewsResult::GetTemplateHash() const
    {
        return TemplateHashValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FDescribeNewsResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FDescribeNewsResult> FDescribeNewsResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FDescribeNewsResult>()
            ->WithItems(Data->HasField(ANSI_TO_TCHAR("items")) ? [Data]() -> TSharedPtr<TArray<Model::FNewsPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("items")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FNewsPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("items")))
                    {
                        v->Add(Model::FNews::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithContentHash(Data->HasField(ANSI_TO_TCHAR("contentHash")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("contentHash"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithTemplateHash(Data->HasField(ANSI_TO_TCHAR("templateHash")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("templateHash"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FDescribeNewsResult::ToJson() const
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
        if (ContentHashValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("contentHash"), ContentHashValue.GetValue());
        }
        if (TemplateHashValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("templateHash"), TemplateHashValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}