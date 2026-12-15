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

#include "Guild/Result/SendRequestByUserIdResult.h"

namespace Gs2::Guild::Result
{
    FSendRequestByUserIdResult::FSendRequestByUserIdResult():
        ItemValue(nullptr),
        SendMemberRequestValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FSendRequestByUserIdResult::FSendRequestByUserIdResult(
        const FSendRequestByUserIdResult& From
    ):
        ItemValue(From.ItemValue),
        SendMemberRequestValue(From.SendMemberRequestValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FSendRequestByUserIdResult> FSendRequestByUserIdResult::WithItem(
        const TSharedPtr<Model::FGuild> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FSendRequestByUserIdResult> FSendRequestByUserIdResult::WithSendMemberRequest(
        const TSharedPtr<Model::FSendMemberRequest> SendMemberRequest
    )
    {
        this->SendMemberRequestValue = SendMemberRequest;
        return SharedThis(this);
    }

    TSharedPtr<FSendRequestByUserIdResult> FSendRequestByUserIdResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FGuild> FSendRequestByUserIdResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<Model::FSendMemberRequest> FSendRequestByUserIdResult::GetSendMemberRequest() const
    {
        if (!SendMemberRequestValue.IsValid())
        {
            return nullptr;
        }
        return SendMemberRequestValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FSendRequestByUserIdResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FSendRequestByUserIdResult> FSendRequestByUserIdResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FSendRequestByUserIdResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FGuildPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FGuild::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithSendMemberRequest(Data->HasField(ANSI_TO_TCHAR("sendMemberRequest")) ? [Data]() -> Model::FSendMemberRequestPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("sendMemberRequest")))
                    {
                        return nullptr;
                    }
                    return Model::FSendMemberRequest::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("sendMemberRequest")));
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FSendRequestByUserIdResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (SendMemberRequestValue != nullptr && SendMemberRequestValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("sendMemberRequest"), SendMemberRequestValue->ToJson());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}