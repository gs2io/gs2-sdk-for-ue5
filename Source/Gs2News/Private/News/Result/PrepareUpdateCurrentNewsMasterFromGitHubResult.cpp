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

#include "News/Result/PrepareUpdateCurrentNewsMasterFromGitHubResult.h"

namespace Gs2::News::Result
{
    FPrepareUpdateCurrentNewsMasterFromGitHubResult::FPrepareUpdateCurrentNewsMasterFromGitHubResult():
        UploadTokenValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FPrepareUpdateCurrentNewsMasterFromGitHubResult::FPrepareUpdateCurrentNewsMasterFromGitHubResult(
        const FPrepareUpdateCurrentNewsMasterFromGitHubResult& From
    ):
        UploadTokenValue(From.UploadTokenValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FPrepareUpdateCurrentNewsMasterFromGitHubResult> FPrepareUpdateCurrentNewsMasterFromGitHubResult::WithUploadToken(
        const TOptional<FString> UploadToken
    )
    {
        this->UploadTokenValue = UploadToken;
        return SharedThis(this);
    }

    TSharedPtr<FPrepareUpdateCurrentNewsMasterFromGitHubResult> FPrepareUpdateCurrentNewsMasterFromGitHubResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TOptional<FString> FPrepareUpdateCurrentNewsMasterFromGitHubResult::GetUploadToken() const
    {
        return UploadTokenValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FPrepareUpdateCurrentNewsMasterFromGitHubResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FPrepareUpdateCurrentNewsMasterFromGitHubResult> FPrepareUpdateCurrentNewsMasterFromGitHubResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FPrepareUpdateCurrentNewsMasterFromGitHubResult>()
            ->WithUploadToken(Data->HasField(ANSI_TO_TCHAR("uploadToken")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("uploadToken"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FPrepareUpdateCurrentNewsMasterFromGitHubResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (UploadTokenValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("uploadToken"), UploadTokenValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}