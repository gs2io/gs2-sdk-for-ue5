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

#include "Deploy/Model/StackParameter.h"

namespace Gs2::Deploy::Model
{
    FStackParameter::FStackParameter():
        NameValue(TOptional<FString>()),
        ValueValue(TOptional<FString>()),
        UsePreviousValueValue(TOptional<bool>())
    {
    }

    FStackParameter::FStackParameter(
        const FStackParameter& From
    ):
        NameValue(From.NameValue),
        ValueValue(From.ValueValue),
        UsePreviousValueValue(From.UsePreviousValueValue)
    {
    }

    TSharedPtr<FStackParameter> FStackParameter::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FStackParameter> FStackParameter::WithValue(
        const TOptional<FString> Value
    )
    {
        this->ValueValue = Value;
        return SharedThis(this);
    }

    TSharedPtr<FStackParameter> FStackParameter::WithUsePreviousValue(
        const TOptional<bool> UsePreviousValue
    )
    {
        this->UsePreviousValueValue = UsePreviousValue;
        return SharedThis(this);
    }
    TOptional<FString> FStackParameter::GetName() const
    {
        return NameValue;
    }
    TOptional<FString> FStackParameter::GetValue() const
    {
        return ValueValue;
    }
    TOptional<bool> FStackParameter::GetUsePreviousValue() const
    {
        return UsePreviousValueValue;
    }

    FString FStackParameter::GetUsePreviousValueString() const
    {
        if (!UsePreviousValueValue.IsSet())
        {
            return FString("null");
        }
        return FString(UsePreviousValueValue.GetValue() ? "true" : "false");
    }

    TSharedPtr<FStackParameter> FStackParameter::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FStackParameter>()
            ->WithName(Data->HasField(ANSI_TO_TCHAR("name")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("name"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithValue(Data->HasField(ANSI_TO_TCHAR("value")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("value"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithUsePreviousValue(Data->HasField(ANSI_TO_TCHAR("usePreviousValue")) ? [Data]() -> TOptional<bool>
                {
                    bool v;
                    if (Data->TryGetBoolField(ANSI_TO_TCHAR("usePreviousValue"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<bool>();
                }() : TOptional<bool>());
    }

    TSharedPtr<FJsonObject> FStackParameter::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (NameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("name"), NameValue.GetValue());
        }
        if (ValueValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("value"), ValueValue.GetValue());
        }
        if (UsePreviousValueValue.IsSet())
        {
            JsonRootObject->SetBoolField(TEXT("usePreviousValue"), UsePreviousValueValue.GetValue());
        }
        return JsonRootObject;
    }

    FString FStackParameter::TypeName = "StackParameter";
}