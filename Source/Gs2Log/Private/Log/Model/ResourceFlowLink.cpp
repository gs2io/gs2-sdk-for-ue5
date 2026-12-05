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

#include "Log/Model/ResourceFlowLink.h"

namespace Gs2::Log::Model
{
    FResourceFlowLink::FResourceFlowLink():
        SourceValue(TOptional<int32>()),
        TargetValue(TOptional<int32>()),
        ValueValue(TOptional<double>()),
        UnitsValue(TOptional<int64>()),
        AmountValue(TOptional<double>())
    {
    }

    FResourceFlowLink::FResourceFlowLink(
        const FResourceFlowLink& From
    ):
        SourceValue(From.SourceValue),
        TargetValue(From.TargetValue),
        ValueValue(From.ValueValue),
        UnitsValue(From.UnitsValue),
        AmountValue(From.AmountValue)
    {
    }

    TSharedPtr<FResourceFlowLink> FResourceFlowLink::WithSource(
        const TOptional<int32> Source
    )
    {
        this->SourceValue = Source;
        return SharedThis(this);
    }

    TSharedPtr<FResourceFlowLink> FResourceFlowLink::WithTarget(
        const TOptional<int32> Target
    )
    {
        this->TargetValue = Target;
        return SharedThis(this);
    }

    TSharedPtr<FResourceFlowLink> FResourceFlowLink::WithValue(
        const TOptional<double> Value
    )
    {
        this->ValueValue = Value;
        return SharedThis(this);
    }

    TSharedPtr<FResourceFlowLink> FResourceFlowLink::WithUnits(
        const TOptional<int64> Units
    )
    {
        this->UnitsValue = Units;
        return SharedThis(this);
    }

    TSharedPtr<FResourceFlowLink> FResourceFlowLink::WithAmount(
        const TOptional<double> Amount
    )
    {
        this->AmountValue = Amount;
        return SharedThis(this);
    }
    TOptional<int32> FResourceFlowLink::GetSource() const
    {
        return SourceValue;
    }

    FString FResourceFlowLink::GetSourceString() const
    {
        if (!SourceValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), SourceValue.GetValue());
    }
    TOptional<int32> FResourceFlowLink::GetTarget() const
    {
        return TargetValue;
    }

    FString FResourceFlowLink::GetTargetString() const
    {
        if (!TargetValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), TargetValue.GetValue());
    }
    TOptional<double> FResourceFlowLink::GetValue() const
    {
        return ValueValue;
    }

    FString FResourceFlowLink::GetValueString() const
    {
        if (!ValueValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%f"), ValueValue.GetValue());
    }
    TOptional<int64> FResourceFlowLink::GetUnits() const
    {
        return UnitsValue;
    }

    FString FResourceFlowLink::GetUnitsString() const
    {
        if (!UnitsValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), UnitsValue.GetValue());
    }
    TOptional<double> FResourceFlowLink::GetAmount() const
    {
        return AmountValue;
    }

    FString FResourceFlowLink::GetAmountString() const
    {
        if (!AmountValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%f"), AmountValue.GetValue());
    }

    TSharedPtr<FResourceFlowLink> FResourceFlowLink::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FResourceFlowLink>()
            ->WithSource(Data->HasField(ANSI_TO_TCHAR("source")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("source"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithTarget(Data->HasField(ANSI_TO_TCHAR("target")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("target"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithValue(Data->HasField(ANSI_TO_TCHAR("value")) ? [Data]() -> TOptional<double>
                {
                    double v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("value"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<double>();
                }() : TOptional<double>())
            ->WithUnits(Data->HasField(ANSI_TO_TCHAR("units")) ? [Data]() -> TOptional<int64>
                {
                    int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("units"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int64>();
                }() : TOptional<int64>())
            ->WithAmount(Data->HasField(ANSI_TO_TCHAR("amount")) ? [Data]() -> TOptional<double>
                {
                    double v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("amount"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<double>();
                }() : TOptional<double>());
    }

    TSharedPtr<FJsonObject> FResourceFlowLink::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (SourceValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("source"), SourceValue.GetValue());
        }
        if (TargetValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("target"), TargetValue.GetValue());
        }
        if (ValueValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("value"), ValueValue.GetValue());
        }
        if (UnitsValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("units"), FString::Printf(TEXT("%lld"), UnitsValue.GetValue()));
        }
        if (AmountValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("amount"), AmountValue.GetValue());
        }
        return JsonRootObject;
    }

    FString FResourceFlowLink::TypeName = "ResourceFlowLink";
}