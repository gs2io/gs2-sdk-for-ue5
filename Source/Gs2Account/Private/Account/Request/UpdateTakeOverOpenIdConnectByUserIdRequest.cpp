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

#include "Account/Request/UpdateTakeOverOpenIdConnectByUserIdRequest.h"

namespace Gs2::Account::Request
{
    FUpdateTakeOverOpenIdConnectByUserIdRequest::FUpdateTakeOverOpenIdConnectByUserIdRequest():
        NamespaceNameValue(TOptional<FString>()),
        UserIdValue(TOptional<FString>()),
        TypeValue(TOptional<int32>()),
        IdTokenValue(TOptional<FString>()),
        AuthorizationCodeValue(TOptional<FString>()),
        TimeOffsetTokenValue(TOptional<FString>())
    {
    }

    FUpdateTakeOverOpenIdConnectByUserIdRequest::FUpdateTakeOverOpenIdConnectByUserIdRequest(
        const FUpdateTakeOverOpenIdConnectByUserIdRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        UserIdValue(From.UserIdValue),
        TypeValue(From.TypeValue),
        IdTokenValue(From.IdTokenValue),
        AuthorizationCodeValue(From.AuthorizationCodeValue),
        TimeOffsetTokenValue(From.TimeOffsetTokenValue)
    {
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectByUserIdRequest> FUpdateTakeOverOpenIdConnectByUserIdRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectByUserIdRequest> FUpdateTakeOverOpenIdConnectByUserIdRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectByUserIdRequest> FUpdateTakeOverOpenIdConnectByUserIdRequest::WithUserId(
        const TOptional<FString> UserId
    )
    {
        this->UserIdValue = UserId;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectByUserIdRequest> FUpdateTakeOverOpenIdConnectByUserIdRequest::WithType(
        const TOptional<int32> Type
    )
    {
        this->TypeValue = Type;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectByUserIdRequest> FUpdateTakeOverOpenIdConnectByUserIdRequest::WithIdToken(
        const TOptional<FString> IdToken
    )
    {
        this->IdTokenValue = IdToken;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectByUserIdRequest> FUpdateTakeOverOpenIdConnectByUserIdRequest::WithAuthorizationCode(
        const TOptional<FString> AuthorizationCode
    )
    {
        this->AuthorizationCodeValue = AuthorizationCode;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectByUserIdRequest> FUpdateTakeOverOpenIdConnectByUserIdRequest::WithTimeOffsetToken(
        const TOptional<FString> TimeOffsetToken
    )
    {
        this->TimeOffsetTokenValue = TimeOffsetToken;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectByUserIdRequest> FUpdateTakeOverOpenIdConnectByUserIdRequest::WithDuplicationAvoider(
        const TOptional<FString> DuplicationAvoider
    )
    {
        this->DuplicationAvoiderValue = DuplicationAvoider;
        return SharedThis(this);
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectByUserIdRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectByUserIdRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectByUserIdRequest::GetUserId() const
    {
        return UserIdValue;
    }

    TOptional<int32> FUpdateTakeOverOpenIdConnectByUserIdRequest::GetType() const
    {
        return TypeValue;
    }

    FString FUpdateTakeOverOpenIdConnectByUserIdRequest::GetTypeString() const
    {
        if (!TypeValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), TypeValue.GetValue());
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectByUserIdRequest::GetIdToken() const
    {
        return IdTokenValue;
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectByUserIdRequest::GetAuthorizationCode() const
    {
        return AuthorizationCodeValue;
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectByUserIdRequest::GetTimeOffsetToken() const
    {
        return TimeOffsetTokenValue;
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectByUserIdRequest::GetDuplicationAvoider() const
    {
        return DuplicationAvoiderValue;
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectByUserIdRequest> FUpdateTakeOverOpenIdConnectByUserIdRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FUpdateTakeOverOpenIdConnectByUserIdRequest>()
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
            ->WithUserId(Data->HasField(ANSI_TO_TCHAR("userId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("userId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithType(Data->HasField(ANSI_TO_TCHAR("type")) ? [Data]() -> TOptional<int32>
              {
                  int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("type"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int32>();
              }() : TOptional<int32>())
            ->WithIdToken(Data->HasField(ANSI_TO_TCHAR("idToken")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("idToken"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithAuthorizationCode(Data->HasField(ANSI_TO_TCHAR("authorizationCode")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("authorizationCode"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithTimeOffsetToken(Data->HasField(ANSI_TO_TCHAR("timeOffsetToken")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("timeOffsetToken"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
          ->WithDuplicationAvoider(Data->HasField(ANSI_TO_TCHAR("duplicationAvoider")) ? TOptional<FString>(Data->GetStringField(ANSI_TO_TCHAR("duplicationAvoider"))) : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FUpdateTakeOverOpenIdConnectByUserIdRequest::ToJson() const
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
        if (UserIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("userId"), UserIdValue.GetValue());
        }
        if (TypeValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("type"), TypeValue.GetValue());
        }
        if (IdTokenValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("idToken"), IdTokenValue.GetValue());
        }
        if (AuthorizationCodeValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("authorizationCode"), AuthorizationCodeValue.GetValue());
        }
        if (TimeOffsetTokenValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("timeOffsetToken"), TimeOffsetTokenValue.GetValue());
        }
        if (DuplicationAvoiderValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("duplicationAvoider"), DuplicationAvoiderValue.GetValue());
        }
        return JsonRootObject;
    }
}