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

#include "Distributor/Result/RunStampSheetWithoutNamespaceResult.h"

namespace Gs2::Distributor::Result
{
    FRunStampSheetWithoutNamespaceResult::FRunStampSheetWithoutNamespaceResult():
        StatusCodeValue(TOptional<int32>()),
        ResultValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FRunStampSheetWithoutNamespaceResult::FRunStampSheetWithoutNamespaceResult(
        const FRunStampSheetWithoutNamespaceResult& From
    ):
        StatusCodeValue(From.StatusCodeValue),
        ResultValue(From.ResultValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FRunStampSheetWithoutNamespaceResult> FRunStampSheetWithoutNamespaceResult::WithStatusCode(
        const TOptional<int32> StatusCode
    )
    {
        this->StatusCodeValue = StatusCode;
        return SharedThis(this);
    }

    TSharedPtr<FRunStampSheetWithoutNamespaceResult> FRunStampSheetWithoutNamespaceResult::WithResult(
        const TOptional<FString> Result
    )
    {
        this->ResultValue = Result;
        return SharedThis(this);
    }

    TSharedPtr<FRunStampSheetWithoutNamespaceResult> FRunStampSheetWithoutNamespaceResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TOptional<int32> FRunStampSheetWithoutNamespaceResult::GetStatusCode() const
    {
        return StatusCodeValue;
    }

    FString FRunStampSheetWithoutNamespaceResult::GetStatusCodeString() const
    {
        if (!StatusCodeValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), StatusCodeValue.GetValue());
    }

    TOptional<FString> FRunStampSheetWithoutNamespaceResult::GetResult() const
    {
        return ResultValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FRunStampSheetWithoutNamespaceResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FRunStampSheetWithoutNamespaceResult> FRunStampSheetWithoutNamespaceResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FRunStampSheetWithoutNamespaceResult>()
            ->WithStatusCode(Data->HasField(ANSI_TO_TCHAR("statusCode")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("statusCode"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithResult(Data->HasField(ANSI_TO_TCHAR("result")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("result"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FRunStampSheetWithoutNamespaceResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (StatusCodeValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("statusCode"), StatusCodeValue.GetValue());
        }
        if (ResultValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("result"), ResultValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}