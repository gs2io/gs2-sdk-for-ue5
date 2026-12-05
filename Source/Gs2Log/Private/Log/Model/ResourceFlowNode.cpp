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

#include "Log/Model/ResourceFlowNode.h"

namespace Gs2::Log::Model
{
    FResourceFlowNode::FResourceFlowNode():
        ColumnValue(TOptional<int32>()),
        KindValue(TOptional<FString>()),
        KeyValue(TOptional<FString>())
    {
    }

    FResourceFlowNode::FResourceFlowNode(
        const FResourceFlowNode& From
    ):
        ColumnValue(From.ColumnValue),
        KindValue(From.KindValue),
        KeyValue(From.KeyValue)
    {
    }

    TSharedPtr<FResourceFlowNode> FResourceFlowNode::WithColumn(
        const TOptional<int32> Column
    )
    {
        this->ColumnValue = Column;
        return SharedThis(this);
    }

    TSharedPtr<FResourceFlowNode> FResourceFlowNode::WithKind(
        const TOptional<FString> Kind
    )
    {
        this->KindValue = Kind;
        return SharedThis(this);
    }

    TSharedPtr<FResourceFlowNode> FResourceFlowNode::WithKey(
        const TOptional<FString> Key
    )
    {
        this->KeyValue = Key;
        return SharedThis(this);
    }
    TOptional<int32> FResourceFlowNode::GetColumn() const
    {
        return ColumnValue;
    }

    FString FResourceFlowNode::GetColumnString() const
    {
        if (!ColumnValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), ColumnValue.GetValue());
    }
    TOptional<FString> FResourceFlowNode::GetKind() const
    {
        return KindValue;
    }
    TOptional<FString> FResourceFlowNode::GetKey() const
    {
        return KeyValue;
    }

    TSharedPtr<FResourceFlowNode> FResourceFlowNode::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FResourceFlowNode>()
            ->WithColumn(Data->HasField(ANSI_TO_TCHAR("column")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("column"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithKind(Data->HasField(ANSI_TO_TCHAR("kind")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("kind"), v))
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
                }() : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FResourceFlowNode::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ColumnValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("column"), ColumnValue.GetValue());
        }
        if (KindValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("kind"), KindValue.GetValue());
        }
        if (KeyValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("key"), KeyValue.GetValue());
        }
        return JsonRootObject;
    }

    FString FResourceFlowNode::TypeName = "ResourceFlowNode";
}