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

namespace Gs2::SerialKey::Request
{
    class FActivateSerialKeyRequest;

    class GS2SERIALKEY_API FActivateSerialKeyRequest final : public TSharedFromThis<FActivateSerialKeyRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> CodeValue;
        
    public:
        
        FActivateSerialKeyRequest();
        FActivateSerialKeyRequest(
            const FActivateSerialKeyRequest& From
        );
        ~FActivateSerialKeyRequest() = default;

        TSharedPtr<FActivateSerialKeyRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FActivateSerialKeyRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FActivateSerialKeyRequest> WithCode(const TOptional<FString> Code);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetCode() const;

        static TSharedPtr<FActivateSerialKeyRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FActivateSerialKeyRequest> FActivateSerialKeyRequestPtr;
}