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

#include "Guild/Result/PromoteSeniorMemberByGuildNameResult.h"

namespace Gs2::Guild::Result
{
    FPromoteSeniorMemberByGuildNameResult::FPromoteSeniorMemberByGuildNameResult():
        ItemValue(nullptr),
        GuildValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FPromoteSeniorMemberByGuildNameResult::FPromoteSeniorMemberByGuildNameResult(
        const FPromoteSeniorMemberByGuildNameResult& From
    ):
        ItemValue(From.ItemValue),
        GuildValue(From.GuildValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FPromoteSeniorMemberByGuildNameResult> FPromoteSeniorMemberByGuildNameResult::WithItem(
        const TSharedPtr<Model::FLastGuildMasterActivity> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FPromoteSeniorMemberByGuildNameResult> FPromoteSeniorMemberByGuildNameResult::WithGuild(
        const TSharedPtr<Model::FGuild> Guild
    )
    {
        this->GuildValue = Guild;
        return SharedThis(this);
    }

    TSharedPtr<FPromoteSeniorMemberByGuildNameResult> FPromoteSeniorMemberByGuildNameResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FLastGuildMasterActivity> FPromoteSeniorMemberByGuildNameResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<Model::FGuild> FPromoteSeniorMemberByGuildNameResult::GetGuild() const
    {
        if (!GuildValue.IsValid())
        {
            return nullptr;
        }
        return GuildValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FPromoteSeniorMemberByGuildNameResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FPromoteSeniorMemberByGuildNameResult> FPromoteSeniorMemberByGuildNameResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FPromoteSeniorMemberByGuildNameResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FLastGuildMasterActivityPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FLastGuildMasterActivity::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithGuild(Data->HasField(ANSI_TO_TCHAR("guild")) ? [Data]() -> Model::FGuildPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("guild")))
                    {
                        return nullptr;
                    }
                    return Model::FGuild::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("guild")));
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FPromoteSeniorMemberByGuildNameResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (GuildValue != nullptr && GuildValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("guild"), GuildValue->ToJson());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}