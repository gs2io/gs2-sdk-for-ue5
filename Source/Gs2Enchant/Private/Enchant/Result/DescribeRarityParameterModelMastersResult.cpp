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

#include "Enchant/Result/DescribeRarityParameterModelMastersResult.h"

namespace Gs2::Enchant::Result
{
    FDescribeRarityParameterModelMastersResult::FDescribeRarityParameterModelMastersResult():
        ItemsValue(nullptr),
        NextPageTokenValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FDescribeRarityParameterModelMastersResult::FDescribeRarityParameterModelMastersResult(
        const FDescribeRarityParameterModelMastersResult& From
    ):
        ItemsValue(From.ItemsValue),
        NextPageTokenValue(From.NextPageTokenValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FDescribeRarityParameterModelMastersResult> FDescribeRarityParameterModelMastersResult::WithItems(
        const TSharedPtr<TArray<TSharedPtr<Model::FRarityParameterModelMaster>>> Items
    )
    {
        this->ItemsValue = Items;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeRarityParameterModelMastersResult> FDescribeRarityParameterModelMastersResult::WithNextPageToken(
        const TOptional<FString> NextPageToken
    )
    {
        this->NextPageTokenValue = NextPageToken;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeRarityParameterModelMastersResult> FDescribeRarityParameterModelMastersResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<TArray<TSharedPtr<Model::FRarityParameterModelMaster>>> FDescribeRarityParameterModelMastersResult::GetItems() const
    {
        if (!ItemsValue.IsValid())
        {
            return nullptr;
        }
        return ItemsValue;
    }

    TOptional<FString> FDescribeRarityParameterModelMastersResult::GetNextPageToken() const
    {
        return NextPageTokenValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FDescribeRarityParameterModelMastersResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FDescribeRarityParameterModelMastersResult> FDescribeRarityParameterModelMastersResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FDescribeRarityParameterModelMastersResult>()
            ->WithItems(Data->HasField(ANSI_TO_TCHAR("items")) ? [Data]() -> TSharedPtr<TArray<Model::FRarityParameterModelMasterPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("items")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FRarityParameterModelMasterPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("items")))
                    {
                        v->Add(Model::FRarityParameterModelMaster::FromJson(JsonObjectValue->AsObject()));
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

    TSharedPtr<FJsonObject> FDescribeRarityParameterModelMastersResult::ToJson() const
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