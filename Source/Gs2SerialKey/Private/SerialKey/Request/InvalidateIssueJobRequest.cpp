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

#include "SerialKey/Request/InvalidateIssueJobRequest.h"

namespace Gs2::SerialKey::Request
{
    FInvalidateIssueJobRequest::FInvalidateIssueJobRequest():
        NamespaceNameValue(TOptional<FString>()),
        CampaignModelNameValue(TOptional<FString>()),
        IssueJobNameValue(TOptional<FString>())
    {
    }

    FInvalidateIssueJobRequest::FInvalidateIssueJobRequest(
        const FInvalidateIssueJobRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        CampaignModelNameValue(From.CampaignModelNameValue),
        IssueJobNameValue(From.IssueJobNameValue)
    {
    }

    TSharedPtr<FInvalidateIssueJobRequest> FInvalidateIssueJobRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FInvalidateIssueJobRequest> FInvalidateIssueJobRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FInvalidateIssueJobRequest> FInvalidateIssueJobRequest::WithCampaignModelName(
        const TOptional<FString> CampaignModelName
    )
    {
        this->CampaignModelNameValue = CampaignModelName;
        return SharedThis(this);
    }

    TSharedPtr<FInvalidateIssueJobRequest> FInvalidateIssueJobRequest::WithIssueJobName(
        const TOptional<FString> IssueJobName
    )
    {
        this->IssueJobNameValue = IssueJobName;
        return SharedThis(this);
    }

    TOptional<FString> FInvalidateIssueJobRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FInvalidateIssueJobRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<FString> FInvalidateIssueJobRequest::GetCampaignModelName() const
    {
        return CampaignModelNameValue;
    }

    TOptional<FString> FInvalidateIssueJobRequest::GetIssueJobName() const
    {
        return IssueJobNameValue;
    }

    TSharedPtr<FInvalidateIssueJobRequest> FInvalidateIssueJobRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FInvalidateIssueJobRequest>()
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
            ->WithCampaignModelName(Data->HasField(ANSI_TO_TCHAR("campaignModelName")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("campaignModelName"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithIssueJobName(Data->HasField(ANSI_TO_TCHAR("issueJobName")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("issueJobName"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FInvalidateIssueJobRequest::ToJson() const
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
        if (CampaignModelNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("campaignModelName"), CampaignModelNameValue.GetValue());
        }
        if (IssueJobNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("issueJobName"), IssueJobNameValue.GetValue());
        }
        return JsonRootObject;
    }
}