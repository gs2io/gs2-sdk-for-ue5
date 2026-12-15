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

#include "News/Result/PrepareUpdateCurrentNewsMasterResult.h"

namespace Gs2::News::Result
{
    FPrepareUpdateCurrentNewsMasterResult::FPrepareUpdateCurrentNewsMasterResult():
        UploadTokenValue(TOptional<FString>()),
        TemplateUploadUrlValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FPrepareUpdateCurrentNewsMasterResult::FPrepareUpdateCurrentNewsMasterResult(
        const FPrepareUpdateCurrentNewsMasterResult& From
    ):
        UploadTokenValue(From.UploadTokenValue),
        TemplateUploadUrlValue(From.TemplateUploadUrlValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FPrepareUpdateCurrentNewsMasterResult> FPrepareUpdateCurrentNewsMasterResult::WithUploadToken(
        const TOptional<FString> UploadToken
    )
    {
        this->UploadTokenValue = UploadToken;
        return SharedThis(this);
    }

    TSharedPtr<FPrepareUpdateCurrentNewsMasterResult> FPrepareUpdateCurrentNewsMasterResult::WithTemplateUploadUrl(
        const TOptional<FString> TemplateUploadUrl
    )
    {
        this->TemplateUploadUrlValue = TemplateUploadUrl;
        return SharedThis(this);
    }

    TSharedPtr<FPrepareUpdateCurrentNewsMasterResult> FPrepareUpdateCurrentNewsMasterResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TOptional<FString> FPrepareUpdateCurrentNewsMasterResult::GetUploadToken() const
    {
        return UploadTokenValue;
    }

    TOptional<FString> FPrepareUpdateCurrentNewsMasterResult::GetTemplateUploadUrl() const
    {
        return TemplateUploadUrlValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FPrepareUpdateCurrentNewsMasterResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FPrepareUpdateCurrentNewsMasterResult> FPrepareUpdateCurrentNewsMasterResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FPrepareUpdateCurrentNewsMasterResult>()
            ->WithUploadToken(Data->HasField(ANSI_TO_TCHAR("uploadToken")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("uploadToken"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithTemplateUploadUrl(Data->HasField(ANSI_TO_TCHAR("templateUploadUrl")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("templateUploadUrl"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FPrepareUpdateCurrentNewsMasterResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (UploadTokenValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("uploadToken"), UploadTokenValue.GetValue());
        }
        if (TemplateUploadUrlValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("templateUploadUrl"), TemplateUploadUrlValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}