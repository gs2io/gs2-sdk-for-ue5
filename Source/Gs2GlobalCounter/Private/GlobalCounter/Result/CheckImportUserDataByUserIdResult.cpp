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

#include "GlobalCounter/Result/CheckImportUserDataByUserIdResult.h"

namespace Gs2::GlobalCounter::Result
{
    FCheckImportUserDataByUserIdResult::FCheckImportUserDataByUserIdResult():
        UrlValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FCheckImportUserDataByUserIdResult::FCheckImportUserDataByUserIdResult(
        const FCheckImportUserDataByUserIdResult& From
    ):
        UrlValue(From.UrlValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FCheckImportUserDataByUserIdResult> FCheckImportUserDataByUserIdResult::WithUrl(
        const TOptional<FString> Url
    )
    {
        this->UrlValue = Url;
        return SharedThis(this);
    }

    TSharedPtr<FCheckImportUserDataByUserIdResult> FCheckImportUserDataByUserIdResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TOptional<FString> FCheckImportUserDataByUserIdResult::GetUrl() const
    {
        return UrlValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FCheckImportUserDataByUserIdResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FCheckImportUserDataByUserIdResult> FCheckImportUserDataByUserIdResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCheckImportUserDataByUserIdResult>()
            ->WithUrl(Data->HasField(ANSI_TO_TCHAR("url")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("url"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FCheckImportUserDataByUserIdResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (UrlValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("url"), UrlValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}