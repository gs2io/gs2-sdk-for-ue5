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

#include "GlobalCounter/Request/ReceiveRewardRequest.h"

namespace Gs2::GlobalCounter::Request
{
    FReceiveRewardRequest::FReceiveRewardRequest():
        NamespaceNameValue(TOptional<FString>()),
        AccessTokenValue(TOptional<FString>()),
        CounterNameValue(TOptional<FString>()),
        TargetIdValue(TOptional<FString>()),
        ThresholdValue(TOptional<int64>()),
        ConfigValue(nullptr)
    {
    }

    FReceiveRewardRequest::FReceiveRewardRequest(
        const FReceiveRewardRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        AccessTokenValue(From.AccessTokenValue),
        CounterNameValue(From.CounterNameValue),
        TargetIdValue(From.TargetIdValue),
        ThresholdValue(From.ThresholdValue),
        ConfigValue(From.ConfigValue)
    {
    }

    TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequest::WithAccessToken(
        const TOptional<FString> AccessToken
    )
    {
        this->AccessTokenValue = AccessToken;
        return SharedThis(this);
    }

    TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequest::WithCounterName(
        const TOptional<FString> CounterName
    )
    {
        this->CounterNameValue = CounterName;
        return SharedThis(this);
    }

    TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequest::WithTargetId(
        const TOptional<FString> TargetId
    )
    {
        this->TargetIdValue = TargetId;
        return SharedThis(this);
    }

    TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequest::WithThreshold(
        const TOptional<int64> Threshold
    )
    {
        this->ThresholdValue = Threshold;
        return SharedThis(this);
    }

    TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequest::WithConfig(
        const TSharedPtr<TArray<TSharedPtr<Model::FConfig>>> Config
    )
    {
        this->ConfigValue = Config;
        return SharedThis(this);
    }

    TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequest::WithDuplicationAvoider(
        const TOptional<FString> DuplicationAvoider
    )
    {
        this->DuplicationAvoiderValue = DuplicationAvoider;
        return SharedThis(this);
    }

    TOptional<FString> FReceiveRewardRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FReceiveRewardRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<FString> FReceiveRewardRequest::GetAccessToken() const
    {
        return AccessTokenValue;
    }

    TOptional<FString> FReceiveRewardRequest::GetCounterName() const
    {
        return CounterNameValue;
    }

    TOptional<FString> FReceiveRewardRequest::GetTargetId() const
    {
        return TargetIdValue;
    }

    TOptional<int64> FReceiveRewardRequest::GetThreshold() const
    {
        return ThresholdValue;
    }

    FString FReceiveRewardRequest::GetThresholdString() const
    {
        if (!ThresholdValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), ThresholdValue.GetValue());
    }

    TSharedPtr<TArray<TSharedPtr<Model::FConfig>>> FReceiveRewardRequest::GetConfig() const
    {
        if (!ConfigValue.IsValid())
        {
            return nullptr;
        }
        return ConfigValue;
    }

    TOptional<FString> FReceiveRewardRequest::GetDuplicationAvoider() const
    {
        return DuplicationAvoiderValue;
    }

    TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FReceiveRewardRequest>()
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
            ->WithAccessToken(Data->HasField(ANSI_TO_TCHAR("xGs2AccessToken")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("xGs2AccessToken"), v))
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
            ->WithTargetId(Data->HasField(ANSI_TO_TCHAR("targetId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("targetId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithThreshold(Data->HasField(ANSI_TO_TCHAR("threshold")) ? [Data]() -> TOptional<int64>
              {
                  int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("threshold"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int64>();
              }() : TOptional<int64>())
          ->WithConfig(Data->HasField(ANSI_TO_TCHAR("config")) ? [Data]() -> TSharedPtr<TArray<Model::FConfigPtr>>
              {
                  if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("config")))
                  {
                      return nullptr;
                  }
                  auto v = MakeShared<TArray<Model::FConfigPtr>>();
                  for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("config")))
                      {
                      v->Add(Model::FConfig::FromJson(JsonObjectValue->AsObject()));
                      }
                  return v;
              }() : nullptr)
          ->WithDuplicationAvoider(Data->HasField(ANSI_TO_TCHAR("duplicationAvoider")) ? TOptional<FString>(Data->GetStringField(ANSI_TO_TCHAR("duplicationAvoider"))) : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FReceiveRewardRequest::ToJson() const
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
        if (AccessTokenValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("xGs2AccessToken"), AccessTokenValue.GetValue());
        }
        if (CounterNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("counterName"), CounterNameValue.GetValue());
        }
        if (TargetIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("targetId"), TargetIdValue.GetValue());
        }
        if (ThresholdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("threshold"), FString::Printf(TEXT("%lld"), ThresholdValue.GetValue()));
        }
        if (ConfigValue != nullptr && ConfigValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *ConfigValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("config"), v);
        }
        if (DuplicationAvoiderValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("duplicationAvoider"), DuplicationAvoiderValue.GetValue());
        }
        return JsonRootObject;
    }
}