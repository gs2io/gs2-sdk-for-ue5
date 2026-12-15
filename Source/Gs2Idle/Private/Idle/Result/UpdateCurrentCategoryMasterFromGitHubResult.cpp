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

#include "Idle/Result/UpdateCurrentCategoryMasterFromGitHubResult.h"

namespace Gs2::Idle::Result
{
    FUpdateCurrentCategoryMasterFromGitHubResult::FUpdateCurrentCategoryMasterFromGitHubResult():
        ItemValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FUpdateCurrentCategoryMasterFromGitHubResult::FUpdateCurrentCategoryMasterFromGitHubResult(
        const FUpdateCurrentCategoryMasterFromGitHubResult& From
    ):
        ItemValue(From.ItemValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FUpdateCurrentCategoryMasterFromGitHubResult> FUpdateCurrentCategoryMasterFromGitHubResult::WithItem(
        const TSharedPtr<Model::FCurrentCategoryMaster> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateCurrentCategoryMasterFromGitHubResult> FUpdateCurrentCategoryMasterFromGitHubResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FCurrentCategoryMaster> FUpdateCurrentCategoryMasterFromGitHubResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FUpdateCurrentCategoryMasterFromGitHubResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FUpdateCurrentCategoryMasterFromGitHubResult> FUpdateCurrentCategoryMasterFromGitHubResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FUpdateCurrentCategoryMasterFromGitHubResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FCurrentCategoryMasterPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FCurrentCategoryMaster::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FUpdateCurrentCategoryMasterFromGitHubResult::ToJson() const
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