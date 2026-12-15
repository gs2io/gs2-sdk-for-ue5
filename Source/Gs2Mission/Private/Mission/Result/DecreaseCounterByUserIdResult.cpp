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

#include "Mission/Result/DecreaseCounterByUserIdResult.h"

namespace Gs2::Mission::Result
{
    FDecreaseCounterByUserIdResult::FDecreaseCounterByUserIdResult():
        ItemValue(nullptr),
        ChangedCompletesValue(nullptr),
        NewlyCompletedMissionTasksValue(nullptr),
        RevertAcquireActionsValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FDecreaseCounterByUserIdResult::FDecreaseCounterByUserIdResult(
        const FDecreaseCounterByUserIdResult& From
    ):
        ItemValue(From.ItemValue),
        ChangedCompletesValue(From.ChangedCompletesValue),
        NewlyCompletedMissionTasksValue(From.NewlyCompletedMissionTasksValue),
        RevertAcquireActionsValue(From.RevertAcquireActionsValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FDecreaseCounterByUserIdResult> FDecreaseCounterByUserIdResult::WithItem(
        const TSharedPtr<Model::FCounter> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FDecreaseCounterByUserIdResult> FDecreaseCounterByUserIdResult::WithChangedCompletes(
        const TSharedPtr<TArray<TSharedPtr<Model::FComplete>>> ChangedCompletes
    )
    {
        this->ChangedCompletesValue = ChangedCompletes;
        return SharedThis(this);
    }

    TSharedPtr<FDecreaseCounterByUserIdResult> FDecreaseCounterByUserIdResult::WithNewlyCompletedMissionTasks(
        const TSharedPtr<TArray<TSharedPtr<Model::FCompletedMissionTask>>> NewlyCompletedMissionTasks
    )
    {
        this->NewlyCompletedMissionTasksValue = NewlyCompletedMissionTasks;
        return SharedThis(this);
    }

    TSharedPtr<FDecreaseCounterByUserIdResult> FDecreaseCounterByUserIdResult::WithRevertAcquireActions(
        const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions
    )
    {
        this->RevertAcquireActionsValue = RevertAcquireActions;
        return SharedThis(this);
    }

    TSharedPtr<FDecreaseCounterByUserIdResult> FDecreaseCounterByUserIdResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FCounter> FDecreaseCounterByUserIdResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FComplete>>> FDecreaseCounterByUserIdResult::GetChangedCompletes() const
    {
        if (!ChangedCompletesValue.IsValid())
        {
            return nullptr;
        }
        return ChangedCompletesValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FCompletedMissionTask>>> FDecreaseCounterByUserIdResult::GetNewlyCompletedMissionTasks() const
    {
        if (!NewlyCompletedMissionTasksValue.IsValid())
        {
            return nullptr;
        }
        return NewlyCompletedMissionTasksValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> FDecreaseCounterByUserIdResult::GetRevertAcquireActions() const
    {
        if (!RevertAcquireActionsValue.IsValid())
        {
            return nullptr;
        }
        return RevertAcquireActionsValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FDecreaseCounterByUserIdResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FDecreaseCounterByUserIdResult> FDecreaseCounterByUserIdResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FDecreaseCounterByUserIdResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FCounterPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FCounter::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithChangedCompletes(Data->HasField(ANSI_TO_TCHAR("changedCompletes")) ? [Data]() -> TSharedPtr<TArray<Model::FCompletePtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("changedCompletes")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FCompletePtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("changedCompletes")))
                    {
                        v->Add(Model::FComplete::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithNewlyCompletedMissionTasks(Data->HasField(ANSI_TO_TCHAR("newlyCompletedMissionTasks")) ? [Data]() -> TSharedPtr<TArray<Model::FCompletedMissionTaskPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("newlyCompletedMissionTasks")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FCompletedMissionTaskPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("newlyCompletedMissionTasks")))
                    {
                        v->Add(Model::FCompletedMissionTask::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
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

    TSharedPtr<FJsonObject> FDecreaseCounterByUserIdResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (ChangedCompletesValue != nullptr && ChangedCompletesValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *ChangedCompletesValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("changedCompletes"), v);
        }
        if (NewlyCompletedMissionTasksValue != nullptr && NewlyCompletedMissionTasksValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *NewlyCompletedMissionTasksValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("newlyCompletedMissionTasks"), v);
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