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

#include "News/Result/WantGrantByUserIdResult.h"

namespace Gs2::News::Result
{
    FWantGrantByUserIdResult::FWantGrantByUserIdResult():
        ItemsValue(nullptr),
        BrowserUrlValue(TOptional<FString>()),
        ZipUrlValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FWantGrantByUserIdResult::FWantGrantByUserIdResult(
        const FWantGrantByUserIdResult& From
    ):
        ItemsValue(From.ItemsValue),
        BrowserUrlValue(From.BrowserUrlValue),
        ZipUrlValue(From.ZipUrlValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FWantGrantByUserIdResult> FWantGrantByUserIdResult::WithItems(
        const TSharedPtr<TArray<TSharedPtr<Model::FSetCookieRequestEntry>>> Items
    )
    {
        this->ItemsValue = Items;
        return SharedThis(this);
    }

    TSharedPtr<FWantGrantByUserIdResult> FWantGrantByUserIdResult::WithBrowserUrl(
        const TOptional<FString> BrowserUrl
    )
    {
        this->BrowserUrlValue = BrowserUrl;
        return SharedThis(this);
    }

    TSharedPtr<FWantGrantByUserIdResult> FWantGrantByUserIdResult::WithZipUrl(
        const TOptional<FString> ZipUrl
    )
    {
        this->ZipUrlValue = ZipUrl;
        return SharedThis(this);
    }

    TSharedPtr<FWantGrantByUserIdResult> FWantGrantByUserIdResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<TArray<TSharedPtr<Model::FSetCookieRequestEntry>>> FWantGrantByUserIdResult::GetItems() const
    {
        if (!ItemsValue.IsValid())
        {
            return nullptr;
        }
        return ItemsValue;
    }

    TOptional<FString> FWantGrantByUserIdResult::GetBrowserUrl() const
    {
        return BrowserUrlValue;
    }

    TOptional<FString> FWantGrantByUserIdResult::GetZipUrl() const
    {
        return ZipUrlValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FWantGrantByUserIdResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FWantGrantByUserIdResult> FWantGrantByUserIdResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FWantGrantByUserIdResult>()
            ->WithItems(Data->HasField(ANSI_TO_TCHAR("items")) ? [Data]() -> TSharedPtr<TArray<Model::FSetCookieRequestEntryPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("items")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FSetCookieRequestEntryPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("items")))
                    {
                        v->Add(Model::FSetCookieRequestEntry::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithBrowserUrl(Data->HasField(ANSI_TO_TCHAR("browserUrl")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("browserUrl"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithZipUrl(Data->HasField(ANSI_TO_TCHAR("zipUrl")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("zipUrl"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FWantGrantByUserIdResult::ToJson() const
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
        if (BrowserUrlValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("browserUrl"), BrowserUrlValue.GetValue());
        }
        if (ZipUrlValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("zipUrl"), ZipUrlValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}