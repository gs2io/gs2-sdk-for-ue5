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

#include "Log/Request/QueryResourceFlowRequest.h"

namespace Gs2::Log::Request
{
    FQueryResourceFlowRequest::FQueryResourceFlowRequest():
        NamespaceNameValue(TOptional<FString>()),
        BeginValue(TOptional<int64>()),
        EndValue(TOptional<int64>()),
        PivotTypeValue(TOptional<FString>()),
        PivotKeyValue(TOptional<FString>()),
        MaxNodesPerColumnValue(TOptional<int32>())
    {
    }

    FQueryResourceFlowRequest::FQueryResourceFlowRequest(
        const FQueryResourceFlowRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        BeginValue(From.BeginValue),
        EndValue(From.EndValue),
        PivotTypeValue(From.PivotTypeValue),
        PivotKeyValue(From.PivotKeyValue),
        MaxNodesPerColumnValue(From.MaxNodesPerColumnValue)
    {
    }

    TSharedPtr<FQueryResourceFlowRequest> FQueryResourceFlowRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowRequest> FQueryResourceFlowRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowRequest> FQueryResourceFlowRequest::WithBegin(
        const TOptional<int64> Begin
    )
    {
        this->BeginValue = Begin;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowRequest> FQueryResourceFlowRequest::WithEnd(
        const TOptional<int64> End
    )
    {
        this->EndValue = End;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowRequest> FQueryResourceFlowRequest::WithPivotType(
        const TOptional<FString> PivotType
    )
    {
        this->PivotTypeValue = PivotType;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowRequest> FQueryResourceFlowRequest::WithPivotKey(
        const TOptional<FString> PivotKey
    )
    {
        this->PivotKeyValue = PivotKey;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowRequest> FQueryResourceFlowRequest::WithMaxNodesPerColumn(
        const TOptional<int32> MaxNodesPerColumn
    )
    {
        this->MaxNodesPerColumnValue = MaxNodesPerColumn;
        return SharedThis(this);
    }

    TOptional<FString> FQueryResourceFlowRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FQueryResourceFlowRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<int64> FQueryResourceFlowRequest::GetBegin() const
    {
        return BeginValue;
    }

    FString FQueryResourceFlowRequest::GetBeginString() const
    {
        if (!BeginValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), BeginValue.GetValue());
    }

    TOptional<int64> FQueryResourceFlowRequest::GetEnd() const
    {
        return EndValue;
    }

    FString FQueryResourceFlowRequest::GetEndString() const
    {
        if (!EndValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), EndValue.GetValue());
    }

    TOptional<FString> FQueryResourceFlowRequest::GetPivotType() const
    {
        return PivotTypeValue;
    }

    TOptional<FString> FQueryResourceFlowRequest::GetPivotKey() const
    {
        return PivotKeyValue;
    }

    TOptional<int32> FQueryResourceFlowRequest::GetMaxNodesPerColumn() const
    {
        return MaxNodesPerColumnValue;
    }

    FString FQueryResourceFlowRequest::GetMaxNodesPerColumnString() const
    {
        if (!MaxNodesPerColumnValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), MaxNodesPerColumnValue.GetValue());
    }

    TSharedPtr<FQueryResourceFlowRequest> FQueryResourceFlowRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FQueryResourceFlowRequest>()
            ->WithContextStack(Data->HasField(ANSI_TO_TCHAR("contextStack")) ? TOptional<FString>(Data->GetStringField(ANSI_TO_TCHAR("contextStack"))) : TOptional<FString>())
            ->WithNamespaceName(Data->HasField(ANSI_TO_TCHAR("namespaceName")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("namespaceName"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithBegin(Data->HasField(ANSI_TO_TCHAR("begin")) ? [Data]() -> TOptional<int64>
              {
                  int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("begin"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int64>();
              }() : TOptional<int64>())
            ->WithEnd(Data->HasField(ANSI_TO_TCHAR("end")) ? [Data]() -> TOptional<int64>
              {
                  int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("end"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int64>();
              }() : TOptional<int64>())
            ->WithPivotType(Data->HasField(ANSI_TO_TCHAR("pivotType")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("pivotType"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithPivotKey(Data->HasField(ANSI_TO_TCHAR("pivotKey")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("pivotKey"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithMaxNodesPerColumn(Data->HasField(ANSI_TO_TCHAR("maxNodesPerColumn")) ? [Data]() -> TOptional<int32>
              {
                  int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("maxNodesPerColumn"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int32>();
              }() : TOptional<int32>());
    }

    TSharedPtr<FJsonObject> FQueryResourceFlowRequest::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ContextStackValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("contextStack"), ContextStackValue.GetValue());
        }
        if (NamespaceNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("namespaceName"), NamespaceNameValue.GetValue());
        }
        if (BeginValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("begin"), FString::Printf(TEXT("%lld"), BeginValue.GetValue()));
        }
        if (EndValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("end"), FString::Printf(TEXT("%lld"), EndValue.GetValue()));
        }
        if (PivotTypeValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("pivotType"), PivotTypeValue.GetValue());
        }
        if (PivotKeyValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("pivotKey"), PivotKeyValue.GetValue());
        }
        if (MaxNodesPerColumnValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("maxNodesPerColumn"), MaxNodesPerColumnValue.GetValue());
        }
        return JsonRootObject;
    }
}