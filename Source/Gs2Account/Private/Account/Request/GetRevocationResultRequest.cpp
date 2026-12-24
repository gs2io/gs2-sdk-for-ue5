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

#include "Account/Request/GetRevocationResultRequest.h"

namespace Gs2::Account::Request
{
    FGetRevocationResultRequest::FGetRevocationResultRequest():
        NamespaceNameValue(TOptional<FString>()),
        ScheduleKeyValue(TOptional<FString>())
    {
    }

    FGetRevocationResultRequest::FGetRevocationResultRequest(
        const FGetRevocationResultRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        ScheduleKeyValue(From.ScheduleKeyValue)
    {
    }

    TSharedPtr<FGetRevocationResultRequest> FGetRevocationResultRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FGetRevocationResultRequest> FGetRevocationResultRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FGetRevocationResultRequest> FGetRevocationResultRequest::WithScheduleKey(
        const TOptional<FString> ScheduleKey
    )
    {
        this->ScheduleKeyValue = ScheduleKey;
        return SharedThis(this);
    }

    TOptional<FString> FGetRevocationResultRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FGetRevocationResultRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<FString> FGetRevocationResultRequest::GetScheduleKey() const
    {
        return ScheduleKeyValue;
    }

    TSharedPtr<FGetRevocationResultRequest> FGetRevocationResultRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FGetRevocationResultRequest>()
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
            ->WithScheduleKey(Data->HasField(ANSI_TO_TCHAR("scheduleKey")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("scheduleKey"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FGetRevocationResultRequest::ToJson() const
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
        if (ScheduleKeyValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("scheduleKey"), ScheduleKeyValue.GetValue());
        }
        return JsonRootObject;
    }
}