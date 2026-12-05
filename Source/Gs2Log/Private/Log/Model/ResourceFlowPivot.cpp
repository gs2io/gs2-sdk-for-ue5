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

#include "Log/Model/ResourceFlowPivot.h"

namespace Gs2::Log::Model
{
    FResourceFlowPivot::FResourceFlowPivot():
        PivotTypeValue(TOptional<FString>()),
        KeyValue(TOptional<FString>()),
        UnitsValue(TOptional<int64>())
    {
    }

    FResourceFlowPivot::FResourceFlowPivot(
        const FResourceFlowPivot& From
    ):
        PivotTypeValue(From.PivotTypeValue),
        KeyValue(From.KeyValue),
        UnitsValue(From.UnitsValue)
    {
    }

    TSharedPtr<FResourceFlowPivot> FResourceFlowPivot::WithPivotType(
        const TOptional<FString> PivotType
    )
    {
        this->PivotTypeValue = PivotType;
        return SharedThis(this);
    }

    TSharedPtr<FResourceFlowPivot> FResourceFlowPivot::WithKey(
        const TOptional<FString> Key
    )
    {
        this->KeyValue = Key;
        return SharedThis(this);
    }

    TSharedPtr<FResourceFlowPivot> FResourceFlowPivot::WithUnits(
        const TOptional<int64> Units
    )
    {
        this->UnitsValue = Units;
        return SharedThis(this);
    }
    TOptional<FString> FResourceFlowPivot::GetPivotType() const
    {
        return PivotTypeValue;
    }
    TOptional<FString> FResourceFlowPivot::GetKey() const
    {
        return KeyValue;
    }
    TOptional<int64> FResourceFlowPivot::GetUnits() const
    {
        return UnitsValue;
    }

    FString FResourceFlowPivot::GetUnitsString() const
    {
        if (!UnitsValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), UnitsValue.GetValue());
    }

    TSharedPtr<FResourceFlowPivot> FResourceFlowPivot::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FResourceFlowPivot>()
            ->WithPivotType(Data->HasField(ANSI_TO_TCHAR("pivotType")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("pivotType"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithKey(Data->HasField(ANSI_TO_TCHAR("key")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("key"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithUnits(Data->HasField(ANSI_TO_TCHAR("units")) ? [Data]() -> TOptional<int64>
                {
                    int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("units"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int64>();
                }() : TOptional<int64>());
    }

    TSharedPtr<FJsonObject> FResourceFlowPivot::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (PivotTypeValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("pivotType"), PivotTypeValue.GetValue());
        }
        if (KeyValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("key"), KeyValue.GetValue());
        }
        if (UnitsValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("units"), FString::Printf(TEXT("%lld"), UnitsValue.GetValue()));
        }
        return JsonRootObject;
    }

    FString FResourceFlowPivot::TypeName = "ResourceFlowPivot";
}