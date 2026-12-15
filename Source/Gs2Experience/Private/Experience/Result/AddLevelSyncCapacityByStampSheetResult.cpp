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

#include "Experience/Result/AddLevelSyncCapacityByStampSheetResult.h"

namespace Gs2::Experience::Result
{
    FAddLevelSyncCapacityByStampSheetResult::FAddLevelSyncCapacityByStampSheetResult():
        ItemValue(nullptr),
        ExperienceModelValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FAddLevelSyncCapacityByStampSheetResult::FAddLevelSyncCapacityByStampSheetResult(
        const FAddLevelSyncCapacityByStampSheetResult& From
    ):
        ItemValue(From.ItemValue),
        ExperienceModelValue(From.ExperienceModelValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FAddLevelSyncCapacityByStampSheetResult> FAddLevelSyncCapacityByStampSheetResult::WithItem(
        const TSharedPtr<Model::FLevelSync> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FAddLevelSyncCapacityByStampSheetResult> FAddLevelSyncCapacityByStampSheetResult::WithExperienceModel(
        const TSharedPtr<Model::FExperienceModel> ExperienceModel
    )
    {
        this->ExperienceModelValue = ExperienceModel;
        return SharedThis(this);
    }

    TSharedPtr<FAddLevelSyncCapacityByStampSheetResult> FAddLevelSyncCapacityByStampSheetResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FLevelSync> FAddLevelSyncCapacityByStampSheetResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<Model::FExperienceModel> FAddLevelSyncCapacityByStampSheetResult::GetExperienceModel() const
    {
        if (!ExperienceModelValue.IsValid())
        {
            return nullptr;
        }
        return ExperienceModelValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FAddLevelSyncCapacityByStampSheetResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FAddLevelSyncCapacityByStampSheetResult> FAddLevelSyncCapacityByStampSheetResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FAddLevelSyncCapacityByStampSheetResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FLevelSyncPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FLevelSync::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithExperienceModel(Data->HasField(ANSI_TO_TCHAR("experienceModel")) ? [Data]() -> Model::FExperienceModelPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("experienceModel")))
                    {
                        return nullptr;
                    }
                    return Model::FExperienceModel::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("experienceModel")));
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FAddLevelSyncCapacityByStampSheetResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (ExperienceModelValue != nullptr && ExperienceModelValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("experienceModel"), ExperienceModelValue->ToJson());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}