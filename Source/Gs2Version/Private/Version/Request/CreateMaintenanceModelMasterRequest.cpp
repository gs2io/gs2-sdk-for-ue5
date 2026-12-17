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

#include "Version/Request/CreateMaintenanceModelMasterRequest.h"

namespace Gs2::Version::Request
{
    FCreateMaintenanceModelMasterRequest::FCreateMaintenanceModelMasterRequest():
        NamespaceNameValue(TOptional<FString>()),
        NameValue(TOptional<FString>()),
        DescriptionValue(TOptional<FString>()),
        MetadataValue(TOptional<FString>()),
        ScheduleEventIdValue(TOptional<FString>()),
        DenySecurityPolicyIdValue(TOptional<FString>()),
        AllowUserIdsValue(nullptr)
    {
    }

    FCreateMaintenanceModelMasterRequest::FCreateMaintenanceModelMasterRequest(
        const FCreateMaintenanceModelMasterRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        NameValue(From.NameValue),
        DescriptionValue(From.DescriptionValue),
        MetadataValue(From.MetadataValue),
        ScheduleEventIdValue(From.ScheduleEventIdValue),
        DenySecurityPolicyIdValue(From.DenySecurityPolicyIdValue),
        AllowUserIdsValue(From.AllowUserIdsValue)
    {
    }

    TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequest::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequest::WithDescription(
        const TOptional<FString> Description
    )
    {
        this->DescriptionValue = Description;
        return SharedThis(this);
    }

    TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequest::WithMetadata(
        const TOptional<FString> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequest::WithScheduleEventId(
        const TOptional<FString> ScheduleEventId
    )
    {
        this->ScheduleEventIdValue = ScheduleEventId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequest::WithDenySecurityPolicyId(
        const TOptional<FString> DenySecurityPolicyId
    )
    {
        this->DenySecurityPolicyIdValue = DenySecurityPolicyId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequest::WithAllowUserIds(
        const TSharedPtr<TArray<FString>> AllowUserIds
    )
    {
        this->AllowUserIdsValue = AllowUserIds;
        return SharedThis(this);
    }

    TOptional<FString> FCreateMaintenanceModelMasterRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FCreateMaintenanceModelMasterRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<FString> FCreateMaintenanceModelMasterRequest::GetName() const
    {
        return NameValue;
    }

    TOptional<FString> FCreateMaintenanceModelMasterRequest::GetDescription() const
    {
        return DescriptionValue;
    }

    TOptional<FString> FCreateMaintenanceModelMasterRequest::GetMetadata() const
    {
        return MetadataValue;
    }

    TOptional<FString> FCreateMaintenanceModelMasterRequest::GetScheduleEventId() const
    {
        return ScheduleEventIdValue;
    }

    TOptional<FString> FCreateMaintenanceModelMasterRequest::GetDenySecurityPolicyId() const
    {
        return DenySecurityPolicyIdValue;
    }

    TSharedPtr<TArray<FString>> FCreateMaintenanceModelMasterRequest::GetAllowUserIds() const
    {
        if (!AllowUserIdsValue.IsValid())
        {
            return nullptr;
        }
        return AllowUserIdsValue;
    }

    TSharedPtr<FCreateMaintenanceModelMasterRequest> FCreateMaintenanceModelMasterRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCreateMaintenanceModelMasterRequest>()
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
            ->WithScheduleEventId(Data->HasField(ANSI_TO_TCHAR("scheduleEventId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("scheduleEventId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithDenySecurityPolicyId(Data->HasField(ANSI_TO_TCHAR("denySecurityPolicyId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("denySecurityPolicyId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
          ->WithAllowUserIds(Data->HasField(ANSI_TO_TCHAR("allowUserIds")) ? [Data]() -> TSharedPtr<TArray<FString>>
              {
                  if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("allowUserIds")))
                  {
                      return nullptr;
                  }
                  auto v = MakeShared<TArray<FString>>();
                  for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("allowUserIds")))
                      {
                      v->Add(JsonObjectValue->AsString());
                      }
                  return v;
              }() : nullptr);
    }

    TSharedPtr<FJsonObject> FCreateMaintenanceModelMasterRequest::ToJson() const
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
        if (ScheduleEventIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("scheduleEventId"), ScheduleEventIdValue.GetValue());
        }
        if (DenySecurityPolicyIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("denySecurityPolicyId"), DenySecurityPolicyIdValue.GetValue());
        }
        if (AllowUserIdsValue != nullptr && AllowUserIdsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *AllowUserIdsValue)
            {
                v.Add(MakeShared<FJsonValueString>(JsonObjectValue));
            }
            JsonRootObject->SetArrayField(TEXT("allowUserIds"), v);
        }
        return JsonRootObject;
    }
}