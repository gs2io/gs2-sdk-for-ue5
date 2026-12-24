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

#include "Account/Request/UpdateTakeOverOpenIdConnectRequest.h"

namespace Gs2::Account::Request
{
    FUpdateTakeOverOpenIdConnectRequest::FUpdateTakeOverOpenIdConnectRequest():
        NamespaceNameValue(TOptional<FString>()),
        AccessTokenValue(TOptional<FString>()),
        TypeValue(TOptional<int32>()),
        IdTokenValue(TOptional<FString>()),
        AuthorizationCodeValue(TOptional<FString>())
    {
    }

    FUpdateTakeOverOpenIdConnectRequest::FUpdateTakeOverOpenIdConnectRequest(
        const FUpdateTakeOverOpenIdConnectRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        AccessTokenValue(From.AccessTokenValue),
        TypeValue(From.TypeValue),
        IdTokenValue(From.IdTokenValue),
        AuthorizationCodeValue(From.AuthorizationCodeValue)
    {
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FUpdateTakeOverOpenIdConnectRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FUpdateTakeOverOpenIdConnectRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FUpdateTakeOverOpenIdConnectRequest::WithAccessToken(
        const TOptional<FString> AccessToken
    )
    {
        this->AccessTokenValue = AccessToken;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FUpdateTakeOverOpenIdConnectRequest::WithType(
        const TOptional<int32> Type
    )
    {
        this->TypeValue = Type;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FUpdateTakeOverOpenIdConnectRequest::WithIdToken(
        const TOptional<FString> IdToken
    )
    {
        this->IdTokenValue = IdToken;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FUpdateTakeOverOpenIdConnectRequest::WithAuthorizationCode(
        const TOptional<FString> AuthorizationCode
    )
    {
        this->AuthorizationCodeValue = AuthorizationCode;
        return SharedThis(this);
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FUpdateTakeOverOpenIdConnectRequest::WithDuplicationAvoider(
        const TOptional<FString> DuplicationAvoider
    )
    {
        this->DuplicationAvoiderValue = DuplicationAvoider;
        return SharedThis(this);
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectRequest::GetAccessToken() const
    {
        return AccessTokenValue;
    }

    TOptional<int32> FUpdateTakeOverOpenIdConnectRequest::GetType() const
    {
        return TypeValue;
    }

    FString FUpdateTakeOverOpenIdConnectRequest::GetTypeString() const
    {
        if (!TypeValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), TypeValue.GetValue());
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectRequest::GetIdToken() const
    {
        return IdTokenValue;
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectRequest::GetAuthorizationCode() const
    {
        return AuthorizationCodeValue;
    }

    TOptional<FString> FUpdateTakeOverOpenIdConnectRequest::GetDuplicationAvoider() const
    {
        return DuplicationAvoiderValue;
    }

    TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FUpdateTakeOverOpenIdConnectRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FUpdateTakeOverOpenIdConnectRequest>()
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
          ->WithDuplicationAvoider(Data->HasField(ANSI_TO_TCHAR("duplicationAvoider")) ? TOptional<FString>(Data->GetStringField(ANSI_TO_TCHAR("duplicationAvoider"))) : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FUpdateTakeOverOpenIdConnectRequest::ToJson() const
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
        if (DuplicationAvoiderValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("duplicationAvoider"), DuplicationAvoiderValue.GetValue());
        }
        return JsonRootObject;
    }
}