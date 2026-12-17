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

#include "Version/Result/CheckVersionByUserIdResult.h"

namespace Gs2::Version::Result
{
    FCheckVersionByUserIdResult::FCheckVersionByUserIdResult():
        ProjectTokenValue(TOptional<FString>()),
        WarningsValue(nullptr),
        ErrorsValue(nullptr),
        MaintenancesValue(nullptr),
        NewContextStackValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FCheckVersionByUserIdResult::FCheckVersionByUserIdResult(
        const FCheckVersionByUserIdResult& From
    ):
        ProjectTokenValue(From.ProjectTokenValue),
        WarningsValue(From.WarningsValue),
        ErrorsValue(From.ErrorsValue),
        MaintenancesValue(From.MaintenancesValue),
        NewContextStackValue(From.NewContextStackValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FCheckVersionByUserIdResult> FCheckVersionByUserIdResult::WithProjectToken(
        const TOptional<FString> ProjectToken
    )
    {
        this->ProjectTokenValue = ProjectToken;
        return SharedThis(this);
    }

    TSharedPtr<FCheckVersionByUserIdResult> FCheckVersionByUserIdResult::WithWarnings(
        const TSharedPtr<TArray<TSharedPtr<Model::FStatus>>> Warnings
    )
    {
        this->WarningsValue = Warnings;
        return SharedThis(this);
    }

    TSharedPtr<FCheckVersionByUserIdResult> FCheckVersionByUserIdResult::WithErrors(
        const TSharedPtr<TArray<TSharedPtr<Model::FStatus>>> Errors
    )
    {
        this->ErrorsValue = Errors;
        return SharedThis(this);
    }

    TSharedPtr<FCheckVersionByUserIdResult> FCheckVersionByUserIdResult::WithMaintenances(
        const TSharedPtr<TArray<TSharedPtr<Model::FMaintenance>>> Maintenances
    )
    {
        this->MaintenancesValue = Maintenances;
        return SharedThis(this);
    }

    TSharedPtr<FCheckVersionByUserIdResult> FCheckVersionByUserIdResult::WithNewContextStack(
        const TOptional<FString> NewContextStack
    )
    {
        this->NewContextStackValue = NewContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FCheckVersionByUserIdResult> FCheckVersionByUserIdResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TOptional<FString> FCheckVersionByUserIdResult::GetProjectToken() const
    {
        return ProjectTokenValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FStatus>>> FCheckVersionByUserIdResult::GetWarnings() const
    {
        if (!WarningsValue.IsValid())
        {
            return nullptr;
        }
        return WarningsValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FStatus>>> FCheckVersionByUserIdResult::GetErrors() const
    {
        if (!ErrorsValue.IsValid())
        {
            return nullptr;
        }
        return ErrorsValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FMaintenance>>> FCheckVersionByUserIdResult::GetMaintenances() const
    {
        if (!MaintenancesValue.IsValid())
        {
            return nullptr;
        }
        return MaintenancesValue;
    }

    TOptional<FString> FCheckVersionByUserIdResult::GetNewContextStack() const
    {
        return NewContextStackValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FCheckVersionByUserIdResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FCheckVersionByUserIdResult> FCheckVersionByUserIdResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCheckVersionByUserIdResult>()
            ->WithProjectToken(Data->HasField(ANSI_TO_TCHAR("projectToken")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("projectToken"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithWarnings(Data->HasField(ANSI_TO_TCHAR("warnings")) ? [Data]() -> TSharedPtr<TArray<Model::FStatusPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("warnings")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FStatusPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("warnings")))
                    {
                        v->Add(Model::FStatus::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithErrors(Data->HasField(ANSI_TO_TCHAR("errors")) ? [Data]() -> TSharedPtr<TArray<Model::FStatusPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("errors")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FStatusPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("errors")))
                    {
                        v->Add(Model::FStatus::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithMaintenances(Data->HasField(ANSI_TO_TCHAR("maintenances")) ? [Data]() -> TSharedPtr<TArray<Model::FMaintenancePtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("maintenances")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FMaintenancePtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("maintenances")))
                    {
                        v->Add(Model::FMaintenance::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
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

    TSharedPtr<FJsonObject> FCheckVersionByUserIdResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ProjectTokenValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("projectToken"), ProjectTokenValue.GetValue());
        }
        if (WarningsValue != nullptr && WarningsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *WarningsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("warnings"), v);
        }
        if (ErrorsValue != nullptr && ErrorsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *ErrorsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("errors"), v);
        }
        if (MaintenancesValue != nullptr && MaintenancesValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *MaintenancesValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("maintenances"), v);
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