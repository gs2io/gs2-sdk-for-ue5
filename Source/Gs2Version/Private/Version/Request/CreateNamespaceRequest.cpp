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

#include "Version/Request/CreateNamespaceRequest.h"

namespace Gs2::Version::Request
{
    FCreateNamespaceRequest::FCreateNamespaceRequest():
        NameValue(TOptional<FString>()),
        DescriptionValue(TOptional<FString>()),
        TransactionSettingValue(nullptr),
        TransactionSettingV2Value(nullptr),
        AssumeUserIdValue(TOptional<FString>()),
        EnforceOnAllRequestsValue(TOptional<bool>()),
        EnforcementExemptSecurityPolicyIdValue(TOptional<FString>()),
        AcceptVersionScriptValue(nullptr),
        CheckVersionTriggerScriptIdValue(TOptional<FString>()),
        LogSettingValue(nullptr)
    {
    }

    FCreateNamespaceRequest::FCreateNamespaceRequest(
        const FCreateNamespaceRequest& From
    ):
        NameValue(From.NameValue),
        DescriptionValue(From.DescriptionValue),
        TransactionSettingValue(From.TransactionSettingValue),
        TransactionSettingV2Value(From.TransactionSettingV2Value),
        AssumeUserIdValue(From.AssumeUserIdValue),
        EnforceOnAllRequestsValue(From.EnforceOnAllRequestsValue),
        EnforcementExemptSecurityPolicyIdValue(From.EnforcementExemptSecurityPolicyIdValue),
        AcceptVersionScriptValue(From.AcceptVersionScriptValue),
        CheckVersionTriggerScriptIdValue(From.CheckVersionTriggerScriptIdValue),
        LogSettingValue(From.LogSettingValue)
    {
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithDescription(
        const TOptional<FString> Description
    )
    {
        this->DescriptionValue = Description;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithTransactionSetting(
        const TSharedPtr<Model::FTransactionSetting> TransactionSetting
    )
    {
        this->TransactionSettingValue = TransactionSetting;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithTransactionSettingV2(
        const TSharedPtr<Model::FTransactionSettingV2> TransactionSettingV2
    )
    {
        this->TransactionSettingV2Value = TransactionSettingV2;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithAssumeUserId(
        const TOptional<FString> AssumeUserId
    )
    {
        this->AssumeUserIdValue = AssumeUserId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithEnforceOnAllRequests(
        const TOptional<bool> EnforceOnAllRequests
    )
    {
        this->EnforceOnAllRequestsValue = EnforceOnAllRequests;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithEnforcementExemptSecurityPolicyId(
        const TOptional<FString> EnforcementExemptSecurityPolicyId
    )
    {
        this->EnforcementExemptSecurityPolicyIdValue = EnforcementExemptSecurityPolicyId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithAcceptVersionScript(
        const TSharedPtr<Model::FScriptSetting> AcceptVersionScript
    )
    {
        this->AcceptVersionScriptValue = AcceptVersionScript;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCheckVersionTriggerScriptId(
        const TOptional<FString> CheckVersionTriggerScriptId
    )
    {
        this->CheckVersionTriggerScriptIdValue = CheckVersionTriggerScriptId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithLogSetting(
        const TSharedPtr<Model::FLogSetting> LogSetting
    )
    {
        this->LogSettingValue = LogSetting;
        return SharedThis(this);
    }

    TOptional<FString> FCreateNamespaceRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetName() const
    {
        return NameValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetDescription() const
    {
        return DescriptionValue;
    }

    TSharedPtr<Model::FTransactionSetting> FCreateNamespaceRequest::GetTransactionSetting() const
    {
        if (!TransactionSettingValue.IsValid())
        {
            return nullptr;
        }
        return TransactionSettingValue;
    }

    TSharedPtr<Model::FTransactionSettingV2> FCreateNamespaceRequest::GetTransactionSettingV2() const
    {
        if (!TransactionSettingV2Value.IsValid())
        {
            return nullptr;
        }
        return TransactionSettingV2Value;
    }

    TOptional<FString> FCreateNamespaceRequest::GetAssumeUserId() const
    {
        return AssumeUserIdValue;
    }

    TOptional<bool> FCreateNamespaceRequest::GetEnforceOnAllRequests() const
    {
        return EnforceOnAllRequestsValue;
    }

    FString FCreateNamespaceRequest::GetEnforceOnAllRequestsString() const
    {
        if (!EnforceOnAllRequestsValue.IsSet())
        {
            return FString("null");
        }
        return FString(EnforceOnAllRequestsValue.GetValue() ? "true" : "false");
    }

    TOptional<FString> FCreateNamespaceRequest::GetEnforcementExemptSecurityPolicyId() const
    {
        return EnforcementExemptSecurityPolicyIdValue;
    }

    TSharedPtr<Model::FScriptSetting> FCreateNamespaceRequest::GetAcceptVersionScript() const
    {
        if (!AcceptVersionScriptValue.IsValid())
        {
            return nullptr;
        }
        return AcceptVersionScriptValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetCheckVersionTriggerScriptId() const
    {
        return CheckVersionTriggerScriptIdValue;
    }

    TSharedPtr<Model::FLogSetting> FCreateNamespaceRequest::GetLogSetting() const
    {
        if (!LogSettingValue.IsValid())
        {
            return nullptr;
        }
        return LogSettingValue;
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCreateNamespaceRequest>()
            ->WithContextStack(Data->HasField(ANSI_TO_TCHAR("contextStack")) ? TOptional<FString>(Data->GetStringField(ANSI_TO_TCHAR("contextStack"))) : TOptional<FString>())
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
          ->WithTransactionSetting(Data->HasField(ANSI_TO_TCHAR("transactionSetting")) ? [Data]() -> Model::FTransactionSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("transactionSetting")))
                  {
                      return nullptr;
                  }
                  return Model::FTransactionSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("transactionSetting")));
              }() : nullptr)
          ->WithTransactionSettingV2(Data->HasField(ANSI_TO_TCHAR("transactionSettingV2")) ? [Data]() -> Model::FTransactionSettingV2Ptr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("transactionSettingV2")))
                  {
                      return nullptr;
                  }
                  return Model::FTransactionSettingV2::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("transactionSettingV2")));
              }() : nullptr)
            ->WithAssumeUserId(Data->HasField(ANSI_TO_TCHAR("assumeUserId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("assumeUserId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithEnforceOnAllRequests(Data->HasField(ANSI_TO_TCHAR("enforceOnAllRequests")) ? [Data]() -> TOptional<bool>
              {
                  bool v;
                    if (Data->TryGetBoolField(ANSI_TO_TCHAR("enforceOnAllRequests"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<bool>();
              }() : TOptional<bool>())
            ->WithEnforcementExemptSecurityPolicyId(Data->HasField(ANSI_TO_TCHAR("enforcementExemptSecurityPolicyId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("enforcementExemptSecurityPolicyId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
          ->WithAcceptVersionScript(Data->HasField(ANSI_TO_TCHAR("acceptVersionScript")) ? [Data]() -> Model::FScriptSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("acceptVersionScript")))
                  {
                      return nullptr;
                  }
                  return Model::FScriptSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("acceptVersionScript")));
              }() : nullptr)
            ->WithCheckVersionTriggerScriptId(Data->HasField(ANSI_TO_TCHAR("checkVersionTriggerScriptId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("checkVersionTriggerScriptId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
          ->WithLogSetting(Data->HasField(ANSI_TO_TCHAR("logSetting")) ? [Data]() -> Model::FLogSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("logSetting")))
                  {
                      return nullptr;
                  }
                  return Model::FLogSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("logSetting")));
              }() : nullptr);
    }

    TSharedPtr<FJsonObject> FCreateNamespaceRequest::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ContextStackValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("contextStack"), ContextStackValue.GetValue());
        }
        if (NameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("name"), NameValue.GetValue());
        }
        if (DescriptionValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("description"), DescriptionValue.GetValue());
        }
        if (TransactionSettingValue != nullptr && TransactionSettingValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("transactionSetting"), TransactionSettingValue->ToJson());
        }
        if (TransactionSettingV2Value != nullptr && TransactionSettingV2Value.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("transactionSettingV2"), TransactionSettingV2Value->ToJson());
        }
        if (AssumeUserIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("assumeUserId"), AssumeUserIdValue.GetValue());
        }
        if (EnforceOnAllRequestsValue.IsSet())
        {
            JsonRootObject->SetBoolField(TEXT("enforceOnAllRequests"), EnforceOnAllRequestsValue.GetValue());
        }
        if (EnforcementExemptSecurityPolicyIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("enforcementExemptSecurityPolicyId"), EnforcementExemptSecurityPolicyIdValue.GetValue());
        }
        if (AcceptVersionScriptValue != nullptr && AcceptVersionScriptValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("acceptVersionScript"), AcceptVersionScriptValue->ToJson());
        }
        if (CheckVersionTriggerScriptIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("checkVersionTriggerScriptId"), CheckVersionTriggerScriptIdValue.GetValue());
        }
        if (LogSettingValue != nullptr && LogSettingValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("logSetting"), LogSettingValue->ToJson());
        }
        return JsonRootObject;
    }
}