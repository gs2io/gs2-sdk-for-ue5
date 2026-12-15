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

#include "Enchant/Result/DescribeBalanceParameterStatusesByUserIdResult.h"

namespace Gs2::Enchant::Result
{
    FDescribeBalanceParameterStatusesByUserIdResult::FDescribeBalanceParameterStatusesByUserIdResult():
        ItemsValue(nullptr),
        NextPageTokenValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FDescribeBalanceParameterStatusesByUserIdResult::FDescribeBalanceParameterStatusesByUserIdResult(
        const FDescribeBalanceParameterStatusesByUserIdResult& From
    ):
        ItemsValue(From.ItemsValue),
        NextPageTokenValue(From.NextPageTokenValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FDescribeBalanceParameterStatusesByUserIdResult> FDescribeBalanceParameterStatusesByUserIdResult::WithItems(
        const TSharedPtr<TArray<TSharedPtr<Model::FBalanceParameterStatus>>> Items
    )
    {
        this->ItemsValue = Items;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeBalanceParameterStatusesByUserIdResult> FDescribeBalanceParameterStatusesByUserIdResult::WithNextPageToken(
        const TOptional<FString> NextPageToken
    )
    {
        this->NextPageTokenValue = NextPageToken;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeBalanceParameterStatusesByUserIdResult> FDescribeBalanceParameterStatusesByUserIdResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<TArray<TSharedPtr<Model::FBalanceParameterStatus>>> FDescribeBalanceParameterStatusesByUserIdResult::GetItems() const
    {
        if (!ItemsValue.IsValid())
        {
            return nullptr;
        }
        return ItemsValue;
    }

    TOptional<FString> FDescribeBalanceParameterStatusesByUserIdResult::GetNextPageToken() const
    {
        return NextPageTokenValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FDescribeBalanceParameterStatusesByUserIdResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FDescribeBalanceParameterStatusesByUserIdResult> FDescribeBalanceParameterStatusesByUserIdResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FDescribeBalanceParameterStatusesByUserIdResult>()
            ->WithItems(Data->HasField(ANSI_TO_TCHAR("items")) ? [Data]() -> TSharedPtr<TArray<Model::FBalanceParameterStatusPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("items")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FBalanceParameterStatusPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("items")))
                    {
                        v->Add(Model::FBalanceParameterStatus::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithNextPageToken(Data->HasField(ANSI_TO_TCHAR("nextPageToken")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("nextPageToken"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FDescribeBalanceParameterStatusesByUserIdResult::ToJson() const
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
        if (NextPageTokenValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("nextPageToken"), NextPageTokenValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}