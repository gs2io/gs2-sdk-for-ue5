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

#include "JobQueue/Result/PushByStampSheetResult.h"

namespace Gs2::JobQueue::Result
{
    FPushByStampSheetResult::FPushByStampSheetResult():
        ItemsValue(nullptr),
        AutoRunValue(TOptional<bool>()),
        MetadataValue(nullptr)
    {
    }

    FPushByStampSheetResult::FPushByStampSheetResult(
        const FPushByStampSheetResult& From
    ):
        ItemsValue(From.ItemsValue),
        AutoRunValue(From.AutoRunValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FPushByStampSheetResult> FPushByStampSheetResult::WithItems(
        const TSharedPtr<TArray<TSharedPtr<Model::FJob>>> Items
    )
    {
        this->ItemsValue = Items;
        return SharedThis(this);
    }

    TSharedPtr<FPushByStampSheetResult> FPushByStampSheetResult::WithAutoRun(
        const TOptional<bool> AutoRun
    )
    {
        this->AutoRunValue = AutoRun;
        return SharedThis(this);
    }

    TSharedPtr<FPushByStampSheetResult> FPushByStampSheetResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<TArray<TSharedPtr<Model::FJob>>> FPushByStampSheetResult::GetItems() const
    {
        if (!ItemsValue.IsValid())
        {
            return nullptr;
        }
        return ItemsValue;
    }

    TOptional<bool> FPushByStampSheetResult::GetAutoRun() const
    {
        return AutoRunValue;
    }

    FString FPushByStampSheetResult::GetAutoRunString() const
    {
        if (!AutoRunValue.IsSet())
        {
            return FString("null");
        }
        return FString(AutoRunValue.GetValue() ? "true" : "false");
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FPushByStampSheetResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FPushByStampSheetResult> FPushByStampSheetResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FPushByStampSheetResult>()
            ->WithItems(Data->HasField(ANSI_TO_TCHAR("items")) ? [Data]() -> TSharedPtr<TArray<Model::FJobPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("items")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FJobPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("items")))
                    {
                        v->Add(Model::FJob::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithAutoRun(Data->HasField(ANSI_TO_TCHAR("autoRun")) ? [Data]() -> TOptional<bool>
                {
                    bool v;
                    if (Data->TryGetBoolField(ANSI_TO_TCHAR("autoRun"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<bool>();
                }() : TOptional<bool>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FPushByStampSheetResult::ToJson() const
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
        if (AutoRunValue.IsSet())
        {
            JsonRootObject->SetBoolField(TEXT("autoRun"), AutoRunValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}