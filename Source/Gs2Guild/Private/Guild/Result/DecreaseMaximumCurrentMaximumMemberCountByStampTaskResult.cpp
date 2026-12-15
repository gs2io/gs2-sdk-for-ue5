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

#include "Guild/Result/DecreaseMaximumCurrentMaximumMemberCountByStampTaskResult.h"

namespace Gs2::Guild::Result
{
    FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult():
        ItemValue(nullptr),
        NewContextStackValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult(
        const FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult& From
    ):
        ItemValue(From.ItemValue),
        NewContextStackValue(From.NewContextStackValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult> FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::WithItem(
        const TSharedPtr<Model::FGuild> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult> FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::WithNewContextStack(
        const TOptional<FString> NewContextStack
    )
    {
        this->NewContextStackValue = NewContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult> FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FGuild> FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TOptional<FString> FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::GetNewContextStack() const
    {
        return NewContextStackValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult> FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FGuildPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FGuild::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithNewContextStack(Data->HasField(ANSI_TO_TCHAR("newContextStack")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("newContextStack"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FDecreaseMaximumCurrentMaximumMemberCountByStampTaskResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (NewContextStackValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("newContextStack"), NewContextStackValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}