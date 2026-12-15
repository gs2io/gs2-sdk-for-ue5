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

#include "Datastore/Result/PrepareDownloadByUserIdAndDataObjectNameAndGenerationResult.h"

namespace Gs2::Datastore::Result
{
    FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult():
        ItemValue(nullptr),
        FileUrlValue(TOptional<FString>()),
        ContentLengthValue(TOptional<int64>()),
        MetadataValue(nullptr)
    {
    }

    FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult(
        const FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult& From
    ):
        ItemValue(From.ItemValue),
        FileUrlValue(From.FileUrlValue),
        ContentLengthValue(From.ContentLengthValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::WithItem(
        const TSharedPtr<Model::FDataObject> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::WithFileUrl(
        const TOptional<FString> FileUrl
    )
    {
        this->FileUrlValue = FileUrl;
        return SharedThis(this);
    }

    TSharedPtr<FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::WithContentLength(
        const TOptional<int64> ContentLength
    )
    {
        this->ContentLengthValue = ContentLength;
        return SharedThis(this);
    }

    TSharedPtr<FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FDataObject> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TOptional<FString> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::GetFileUrl() const
    {
        return FileUrlValue;
    }

    TOptional<int64> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::GetContentLength() const
    {
        return ContentLengthValue;
    }

    FString FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::GetContentLengthString() const
    {
        if (!ContentLengthValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), ContentLengthValue.GetValue());
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FDataObjectPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FDataObject::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithFileUrl(Data->HasField(ANSI_TO_TCHAR("fileUrl")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("fileUrl"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithContentLength(Data->HasField(ANSI_TO_TCHAR("contentLength")) ? [Data]() -> TOptional<int64>
                {
                    int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("contentLength"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int64>();
                }() : TOptional<int64>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FPrepareDownloadByUserIdAndDataObjectNameAndGenerationResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (FileUrlValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("fileUrl"), FileUrlValue.GetValue());
        }
        if (ContentLengthValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("contentLength"), FString::Printf(TEXT("%lld"), ContentLengthValue.GetValue()));
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}