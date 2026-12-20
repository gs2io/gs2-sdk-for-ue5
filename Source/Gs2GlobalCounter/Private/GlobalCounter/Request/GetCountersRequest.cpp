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

#include "GlobalCounter/Request/GetCountersRequest.h"

namespace Gs2::GlobalCounter::Request
{
    FGetCountersRequest::FGetCountersRequest():
        NamespaceNameValue(TOptional<FString>()),
        CounterNameValue(TOptional<FString>()),
        TargetIdsValue(nullptr),
        SeasonValue(TOptional<int64>())
    {
    }

    FGetCountersRequest::FGetCountersRequest(
        const FGetCountersRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        CounterNameValue(From.CounterNameValue),
        TargetIdsValue(From.TargetIdsValue),
        SeasonValue(From.SeasonValue)
    {
    }

    TSharedPtr<FGetCountersRequest> FGetCountersRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FGetCountersRequest> FGetCountersRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FGetCountersRequest> FGetCountersRequest::WithCounterName(
        const TOptional<FString> CounterName
    )
    {
        this->CounterNameValue = CounterName;
        return SharedThis(this);
    }

    TSharedPtr<FGetCountersRequest> FGetCountersRequest::WithTargetIds(
        const TSharedPtr<TArray<FString>> TargetIds
    )
    {
        this->TargetIdsValue = TargetIds;
        return SharedThis(this);
    }

    TSharedPtr<FGetCountersRequest> FGetCountersRequest::WithSeason(
        const TOptional<int64> Season
    )
    {
        this->SeasonValue = Season;
        return SharedThis(this);
    }

    TOptional<FString> FGetCountersRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FGetCountersRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<FString> FGetCountersRequest::GetCounterName() const
    {
        return CounterNameValue;
    }

    TSharedPtr<TArray<FString>> FGetCountersRequest::GetTargetIds() const
    {
        if (!TargetIdsValue.IsValid())
        {
            return nullptr;
        }
        return TargetIdsValue;
    }

    TOptional<int64> FGetCountersRequest::GetSeason() const
    {
        return SeasonValue;
    }

    FString FGetCountersRequest::GetSeasonString() const
    {
        if (!SeasonValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), SeasonValue.GetValue());
    }

    TSharedPtr<FGetCountersRequest> FGetCountersRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FGetCountersRequest>()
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
            ->WithCounterName(Data->HasField(ANSI_TO_TCHAR("counterName")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("counterName"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
          ->WithTargetIds(Data->HasField(ANSI_TO_TCHAR("targetIds")) ? [Data]() -> TSharedPtr<TArray<FString>>
              {
                  if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("targetIds")))
                  {
                      return nullptr;
                  }
                  auto v = MakeShared<TArray<FString>>();
                  for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("targetIds")))
                      {
                      v->Add(JsonObjectValue->AsString());
                      }
                  return v;
              }() : nullptr)
            ->WithSeason(Data->HasField(ANSI_TO_TCHAR("season")) ? [Data]() -> TOptional<int64>
              {
                  int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("season"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int64>();
              }() : TOptional<int64>());
    }

    TSharedPtr<FJsonObject> FGetCountersRequest::ToJson() const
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
        if (CounterNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("counterName"), CounterNameValue.GetValue());
        }
        if (TargetIdsValue != nullptr && TargetIdsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *TargetIdsValue)
            {
                v.Add(MakeShared<FJsonValueString>(JsonObjectValue));
            }
            JsonRootObject->SetArrayField(TEXT("targetIds"), v);
        }
        if (SeasonValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("season"), FString::Printf(TEXT("%lld"), SeasonValue.GetValue()));
        }
        return JsonRootObject;
    }
}