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

#include "GlobalCounter/Result/GetNamespaceStatusResult.h"

namespace Gs2::GlobalCounter::Result
{
    FGetNamespaceStatusResult::FGetNamespaceStatusResult():
        StatusValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FGetNamespaceStatusResult::FGetNamespaceStatusResult(
        const FGetNamespaceStatusResult& From
    ):
        StatusValue(From.StatusValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FGetNamespaceStatusResult> FGetNamespaceStatusResult::WithStatus(
        const TOptional<FString> Status
    )
    {
        this->StatusValue = Status;
        return SharedThis(this);
    }

    TSharedPtr<FGetNamespaceStatusResult> FGetNamespaceStatusResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TOptional<FString> FGetNamespaceStatusResult::GetStatus() const
    {
        return StatusValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FGetNamespaceStatusResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FGetNamespaceStatusResult> FGetNamespaceStatusResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FGetNamespaceStatusResult>()
            ->WithStatus(Data->HasField(ANSI_TO_TCHAR("status")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("status"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FGetNamespaceStatusResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (StatusValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("status"), StatusValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}