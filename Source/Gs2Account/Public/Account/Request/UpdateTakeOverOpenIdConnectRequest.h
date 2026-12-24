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

#pragma once

#include "CoreMinimal.h"
#include "Dom/JsonObject.h"

namespace Gs2::Account::Request
{
    class FUpdateTakeOverOpenIdConnectRequest;

    class GS2ACCOUNT_API FUpdateTakeOverOpenIdConnectRequest final : public TSharedFromThis<FUpdateTakeOverOpenIdConnectRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> AccessTokenValue;
        TOptional<int32> TypeValue;
        TOptional<FString> IdTokenValue;
        TOptional<FString> AuthorizationCodeValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FUpdateTakeOverOpenIdConnectRequest();
        FUpdateTakeOverOpenIdConnectRequest(
            const FUpdateTakeOverOpenIdConnectRequest& From
        );
        ~FUpdateTakeOverOpenIdConnectRequest() = default;

        TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> WithAccessToken(const TOptional<FString> AccessToken);
        TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> WithType(const TOptional<int32> Type);
        TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> WithIdToken(const TOptional<FString> IdToken);
        TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> WithAuthorizationCode(const TOptional<FString> AuthorizationCode);
        TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetAccessToken() const;
        TOptional<int32> GetType() const;
        FString GetTypeString() const;
        TOptional<FString> GetIdToken() const;
        TOptional<FString> GetAuthorizationCode() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateTakeOverOpenIdConnectRequest> FUpdateTakeOverOpenIdConnectRequestPtr;
}