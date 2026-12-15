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

#include "Experience/Result/SubExperienceByUserIdResult.h"

namespace Gs2::Experience::Result
{
    FSubExperienceByUserIdResult::FSubExperienceByUserIdResult():
        ItemValue(nullptr),
        RevertAcquireActionsValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FSubExperienceByUserIdResult::FSubExperienceByUserIdResult(
        const FSubExperienceByUserIdResult& From
    ):
        ItemValue(From.ItemValue),
        RevertAcquireActionsValue(From.RevertAcquireActionsValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FSubExperienceByUserIdResult> FSubExperienceByUserIdResult::WithItem(
        const TSharedPtr<Model::FStatus> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FSubExperienceByUserIdResult> FSubExperienceByUserIdResult::WithRevertAcquireActions(
        const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions
    )
    {
        this->RevertAcquireActionsValue = RevertAcquireActions;
        return SharedThis(this);
    }

    TSharedPtr<FSubExperienceByUserIdResult> FSubExperienceByUserIdResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FStatus> FSubExperienceByUserIdResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> FSubExperienceByUserIdResult::GetRevertAcquireActions() const
    {
        if (!RevertAcquireActionsValue.IsValid())
        {
            return nullptr;
        }
        return RevertAcquireActionsValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FSubExperienceByUserIdResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FSubExperienceByUserIdResult> FSubExperienceByUserIdResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FSubExperienceByUserIdResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FStatusPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FStatus::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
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

    TSharedPtr<FJsonObject> FSubExperienceByUserIdResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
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