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

#include "Dictionary/Result/DeleteEntriesByUserIdResult.h"

namespace Gs2::Dictionary::Result
{
    FDeleteEntriesByUserIdResult::FDeleteEntriesByUserIdResult():
        ItemsValue(nullptr),
        RevertAcquireActionsValue(nullptr)
    {
    }

    FDeleteEntriesByUserIdResult::FDeleteEntriesByUserIdResult(
        const FDeleteEntriesByUserIdResult& From
    ):
        ItemsValue(From.ItemsValue),
        RevertAcquireActionsValue(From.RevertAcquireActionsValue)
    {
    }

    TSharedPtr<FDeleteEntriesByUserIdResult> FDeleteEntriesByUserIdResult::WithItems(
        const TSharedPtr<TArray<TSharedPtr<Model::FEntry>>> Items
    )
    {
        this->ItemsValue = Items;
        return SharedThis(this);
    }

    TSharedPtr<FDeleteEntriesByUserIdResult> FDeleteEntriesByUserIdResult::WithRevertAcquireActions(
        const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions
    )
    {
        this->RevertAcquireActionsValue = RevertAcquireActions;
        return SharedThis(this);
    }

    TSharedPtr<TArray<TSharedPtr<Model::FEntry>>> FDeleteEntriesByUserIdResult::GetItems() const
    {
        if (!ItemsValue.IsValid())
        {
            return nullptr;
        }
        return ItemsValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> FDeleteEntriesByUserIdResult::GetRevertAcquireActions() const
    {
        if (!RevertAcquireActionsValue.IsValid())
        {
            return nullptr;
        }
        return RevertAcquireActionsValue;
    }

    TSharedPtr<FDeleteEntriesByUserIdResult> FDeleteEntriesByUserIdResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FDeleteEntriesByUserIdResult>()
            ->WithItems(Data->HasField(ANSI_TO_TCHAR("items")) ? [Data]() -> TSharedPtr<TArray<Model::FEntryPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("items")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FEntryPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("items")))
                    {
                        v->Add(Model::FEntry::FromJson(JsonObjectValue->AsObject()));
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
                 }() : nullptr);
    }

    TSharedPtr<FJsonObject> FDeleteEntriesByUserIdResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemsValue != nullptr && ItemsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *ItemsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("items"), v);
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
        return JsonRootObject;
    }
}