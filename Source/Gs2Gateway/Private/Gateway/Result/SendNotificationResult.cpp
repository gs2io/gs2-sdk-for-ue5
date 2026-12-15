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

#include "Gateway/Result/SendNotificationResult.h"

namespace Gs2::Gateway::Result
{
    FSendNotificationResult::FSendNotificationResult():
        ProtocolValue(TOptional<FString>()),
        SendConnectionIdsValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FSendNotificationResult::FSendNotificationResult(
        const FSendNotificationResult& From
    ):
        ProtocolValue(From.ProtocolValue),
        SendConnectionIdsValue(From.SendConnectionIdsValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FSendNotificationResult> FSendNotificationResult::WithProtocol(
        const TOptional<FString> Protocol
    )
    {
        this->ProtocolValue = Protocol;
        return SharedThis(this);
    }

    TSharedPtr<FSendNotificationResult> FSendNotificationResult::WithSendConnectionIds(
        const TSharedPtr<TArray<FString>> SendConnectionIds
    )
    {
        this->SendConnectionIdsValue = SendConnectionIds;
        return SharedThis(this);
    }

    TSharedPtr<FSendNotificationResult> FSendNotificationResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TOptional<FString> FSendNotificationResult::GetProtocol() const
    {
        return ProtocolValue;
    }

    TSharedPtr<TArray<FString>> FSendNotificationResult::GetSendConnectionIds() const
    {
        if (!SendConnectionIdsValue.IsValid())
        {
            return nullptr;
        }
        return SendConnectionIdsValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FSendNotificationResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FSendNotificationResult> FSendNotificationResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FSendNotificationResult>()
            ->WithProtocol(Data->HasField(ANSI_TO_TCHAR("protocol")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("protocol"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithSendConnectionIds(Data->HasField(ANSI_TO_TCHAR("sendConnectionIds")) ? [Data]() -> TSharedPtr<TArray<FString>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("sendConnectionIds")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<FString>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("sendConnectionIds")))
                    {
                        v->Add(JsonObjectValue->AsString());
                    }
                    return v;
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FSendNotificationResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ProtocolValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("protocol"), ProtocolValue.GetValue());
        }
        if (SendConnectionIdsValue != nullptr && SendConnectionIdsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *SendConnectionIdsValue)
            {
                v.Add(MakeShared<FJsonValueString>(JsonObjectValue));
            }
            JsonRootObject->SetArrayField(TEXT("sendConnectionIds"), v);
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}