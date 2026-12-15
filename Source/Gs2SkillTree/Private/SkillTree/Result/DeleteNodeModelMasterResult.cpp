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

#include "SkillTree/Result/DeleteNodeModelMasterResult.h"

namespace Gs2::SkillTree::Result
{
    FDeleteNodeModelMasterResult::FDeleteNodeModelMasterResult():
        ItemValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FDeleteNodeModelMasterResult::FDeleteNodeModelMasterResult(
        const FDeleteNodeModelMasterResult& From
    ):
        ItemValue(From.ItemValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FDeleteNodeModelMasterResult> FDeleteNodeModelMasterResult::WithItem(
        const TSharedPtr<Model::FNodeModelMaster> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FDeleteNodeModelMasterResult> FDeleteNodeModelMasterResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FNodeModelMaster> FDeleteNodeModelMasterResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FDeleteNodeModelMasterResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FDeleteNodeModelMasterResult> FDeleteNodeModelMasterResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FDeleteNodeModelMasterResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FNodeModelMasterPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FNodeModelMaster::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FDeleteNodeModelMasterResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}