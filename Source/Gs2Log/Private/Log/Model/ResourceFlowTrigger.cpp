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

#include "Log/Model/ResourceFlowTrigger.h"

namespace Gs2::Log::Model
{
    FResourceFlowTrigger::FResourceFlowTrigger():
        KeyValue(TOptional<FString>()),
        CountValue(TOptional<double>())
    {
    }

    FResourceFlowTrigger::FResourceFlowTrigger(
        const FResourceFlowTrigger& From
    ):
        KeyValue(From.KeyValue),
        CountValue(From.CountValue)
    {
    }

    TSharedPtr<FResourceFlowTrigger> FResourceFlowTrigger::WithKey(
        const TOptional<FString> Key
    )
    {
        this->KeyValue = Key;
        return SharedThis(this);
    }

    TSharedPtr<FResourceFlowTrigger> FResourceFlowTrigger::WithCount(
        const TOptional<double> Count
    )
    {
        this->CountValue = Count;
        return SharedThis(this);
    }
    TOptional<FString> FResourceFlowTrigger::GetKey() const
    {
        return KeyValue;
    }
    TOptional<double> FResourceFlowTrigger::GetCount() const
    {
        return CountValue;
    }

    FString FResourceFlowTrigger::GetCountString() const
    {
        if (!CountValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%f"), CountValue.GetValue());
    }

    TSharedPtr<FResourceFlowTrigger> FResourceFlowTrigger::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FResourceFlowTrigger>()
            ->WithKey(Data->HasField(ANSI_TO_TCHAR("key")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("key"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithCount(Data->HasField(ANSI_TO_TCHAR("count")) ? [Data]() -> TOptional<double>
                {
                    double v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("count"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<double>();
                }() : TOptional<double>());
    }

    TSharedPtr<FJsonObject> FResourceFlowTrigger::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (KeyValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("key"), KeyValue.GetValue());
        }
        if (CountValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("count"), CountValue.GetValue());
        }
        return JsonRootObject;
    }

    FString FResourceFlowTrigger::TypeName = "ResourceFlowTrigger";
}