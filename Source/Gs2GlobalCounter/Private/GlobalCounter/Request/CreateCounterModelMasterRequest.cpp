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

#include "GlobalCounter/Request/CreateCounterModelMasterRequest.h"

namespace Gs2::GlobalCounter::Request
{
    FCreateCounterModelMasterRequest::FCreateCounterModelMasterRequest():
        NamespaceNameValue(TOptional<FString>()),
        NameValue(TOptional<FString>()),
        DescriptionValue(TOptional<FString>()),
        MetadataValue(TOptional<FString>()),
        PerUserLimitValue(TOptional<int64>()),
        ScheduleEventIdValue(TOptional<FString>()),
        MinimumShardCountValue(TOptional<int32>()),
        RewardsValue(nullptr)
    {
    }

    FCreateCounterModelMasterRequest::FCreateCounterModelMasterRequest(
        const FCreateCounterModelMasterRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        NameValue(From.NameValue),
        DescriptionValue(From.DescriptionValue),
        MetadataValue(From.MetadataValue),
        PerUserLimitValue(From.PerUserLimitValue),
        ScheduleEventIdValue(From.ScheduleEventIdValue),
        MinimumShardCountValue(From.MinimumShardCountValue),
        RewardsValue(From.RewardsValue)
    {
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::WithDescription(
        const TOptional<FString> Description
    )
    {
        this->DescriptionValue = Description;
        return SharedThis(this);
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::WithMetadata(
        const TOptional<FString> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::WithPerUserLimit(
        const TOptional<int64> PerUserLimit
    )
    {
        this->PerUserLimitValue = PerUserLimit;
        return SharedThis(this);
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::WithScheduleEventId(
        const TOptional<FString> ScheduleEventId
    )
    {
        this->ScheduleEventIdValue = ScheduleEventId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::WithMinimumShardCount(
        const TOptional<int32> MinimumShardCount
    )
    {
        this->MinimumShardCountValue = MinimumShardCount;
        return SharedThis(this);
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::WithRewards(
        const TSharedPtr<TArray<TSharedPtr<Model::FCounterReward>>> Rewards
    )
    {
        this->RewardsValue = Rewards;
        return SharedThis(this);
    }

    TOptional<FString> FCreateCounterModelMasterRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FCreateCounterModelMasterRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<FString> FCreateCounterModelMasterRequest::GetName() const
    {
        return NameValue;
    }

    TOptional<FString> FCreateCounterModelMasterRequest::GetDescription() const
    {
        return DescriptionValue;
    }

    TOptional<FString> FCreateCounterModelMasterRequest::GetMetadata() const
    {
        return MetadataValue;
    }

    TOptional<int64> FCreateCounterModelMasterRequest::GetPerUserLimit() const
    {
        return PerUserLimitValue;
    }

    FString FCreateCounterModelMasterRequest::GetPerUserLimitString() const
    {
        if (!PerUserLimitValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), PerUserLimitValue.GetValue());
    }

    TOptional<FString> FCreateCounterModelMasterRequest::GetScheduleEventId() const
    {
        return ScheduleEventIdValue;
    }

    TOptional<int32> FCreateCounterModelMasterRequest::GetMinimumShardCount() const
    {
        return MinimumShardCountValue;
    }

    FString FCreateCounterModelMasterRequest::GetMinimumShardCountString() const
    {
        if (!MinimumShardCountValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), MinimumShardCountValue.GetValue());
    }

    TSharedPtr<TArray<TSharedPtr<Model::FCounterReward>>> FCreateCounterModelMasterRequest::GetRewards() const
    {
        if (!RewardsValue.IsValid())
        {
            return nullptr;
        }
        return RewardsValue;
    }

    TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCreateCounterModelMasterRequest>()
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
            ->WithName(Data->HasField(ANSI_TO_TCHAR("name")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("name"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithDescription(Data->HasField(ANSI_TO_TCHAR("description")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("description"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithMetadata(Data->HasField(ANSI_TO_TCHAR("metadata")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("metadata"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithPerUserLimit(Data->HasField(ANSI_TO_TCHAR("perUserLimit")) ? [Data]() -> TOptional<int64>
              {
                  int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("perUserLimit"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int64>();
              }() : TOptional<int64>())
            ->WithScheduleEventId(Data->HasField(ANSI_TO_TCHAR("scheduleEventId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("scheduleEventId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithMinimumShardCount(Data->HasField(ANSI_TO_TCHAR("minimumShardCount")) ? [Data]() -> TOptional<int32>
              {
                  int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("minimumShardCount"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int32>();
              }() : TOptional<int32>())
          ->WithRewards(Data->HasField(ANSI_TO_TCHAR("rewards")) ? [Data]() -> TSharedPtr<TArray<Model::FCounterRewardPtr>>
              {
                  if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("rewards")))
                  {
                      return nullptr;
                  }
                  auto v = MakeShared<TArray<Model::FCounterRewardPtr>>();
                  for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("rewards")))
                      {
                      v->Add(Model::FCounterReward::FromJson(JsonObjectValue->AsObject()));
                      }
                  return v;
              }() : nullptr);
    }

    TSharedPtr<FJsonObject> FCreateCounterModelMasterRequest::ToJson() const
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
        if (NameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("name"), NameValue.GetValue());
        }
        if (DescriptionValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("description"), DescriptionValue.GetValue());
        }
        if (MetadataValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("metadata"), MetadataValue.GetValue());
        }
        if (PerUserLimitValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("perUserLimit"), FString::Printf(TEXT("%lld"), PerUserLimitValue.GetValue()));
        }
        if (ScheduleEventIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("scheduleEventId"), ScheduleEventIdValue.GetValue());
        }
        if (MinimumShardCountValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("minimumShardCount"), MinimumShardCountValue.GetValue());
        }
        if (RewardsValue != nullptr && RewardsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *RewardsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("rewards"), v);
        }
        return JsonRootObject;
    }
}