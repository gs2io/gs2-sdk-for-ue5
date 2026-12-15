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

#include "Experience/Result/SubLevelSyncCapacityResult.h"

namespace Gs2::Experience::Result
{
    FSubLevelSyncCapacityResult::FSubLevelSyncCapacityResult():
        ItemValue(nullptr),
        ExperienceModelValue(nullptr),
        RevertAcquireActionsValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FSubLevelSyncCapacityResult::FSubLevelSyncCapacityResult(
        const FSubLevelSyncCapacityResult& From
    ):
        ItemValue(From.ItemValue),
        ExperienceModelValue(From.ExperienceModelValue),
        RevertAcquireActionsValue(From.RevertAcquireActionsValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FSubLevelSyncCapacityResult> FSubLevelSyncCapacityResult::WithItem(
        const TSharedPtr<Model::FLevelSync> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FSubLevelSyncCapacityResult> FSubLevelSyncCapacityResult::WithExperienceModel(
        const TSharedPtr<Model::FExperienceModel> ExperienceModel
    )
    {
        this->ExperienceModelValue = ExperienceModel;
        return SharedThis(this);
    }

    TSharedPtr<FSubLevelSyncCapacityResult> FSubLevelSyncCapacityResult::WithRevertAcquireActions(
        const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions
    )
    {
        this->RevertAcquireActionsValue = RevertAcquireActions;
        return SharedThis(this);
    }

    TSharedPtr<FSubLevelSyncCapacityResult> FSubLevelSyncCapacityResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FLevelSync> FSubLevelSyncCapacityResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<Model::FExperienceModel> FSubLevelSyncCapacityResult::GetExperienceModel() const
    {
        if (!ExperienceModelValue.IsValid())
        {
            return nullptr;
        }
        return ExperienceModelValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> FSubLevelSyncCapacityResult::GetRevertAcquireActions() const
    {
        if (!RevertAcquireActionsValue.IsValid())
        {
            return nullptr;
        }
        return RevertAcquireActionsValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FSubLevelSyncCapacityResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FSubLevelSyncCapacityResult> FSubLevelSyncCapacityResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FSubLevelSyncCapacityResult>()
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
            ->WithRevertAcquireActions(Data->HasField(ANSI_TO_TCHAR("revertAcquireActions")) ? [Data]() -> TSharedPtr<TArray<Model::FAcquireActionPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("revertAcquireActions")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FAcquireActionPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("revertAcquireActions")))
                    {
                        v->Add(Model::FAcquireAction::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FSubLevelSyncCapacityResult::ToJson() const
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
        if (RevertAcquireActionsValue != nullptr && RevertAcquireActionsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *RevertAcquireActionsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("revertAcquireActions"), v);
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}