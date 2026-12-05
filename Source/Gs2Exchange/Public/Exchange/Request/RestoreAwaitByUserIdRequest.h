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
#include "../Model/Await.h"

namespace Gs2::Exchange::Request
{
    class FRestoreAwaitByUserIdRequest;

    class GS2EXCHANGE_API FRestoreAwaitByUserIdRequest final : public TSharedFromThis<FRestoreAwaitByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TSharedPtr<Model::FAwait> ExchangeAwaitValue;
        TOptional<FString> TimeOffsetTokenValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FRestoreAwaitByUserIdRequest();
        FRestoreAwaitByUserIdRequest(
            const FRestoreAwaitByUserIdRequest& From
        );
        ~FRestoreAwaitByUserIdRequest() = default;

        TSharedPtr<FRestoreAwaitByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FRestoreAwaitByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FRestoreAwaitByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FRestoreAwaitByUserIdRequest> WithExchangeAwait(const TSharedPtr<Model::FAwait> ExchangeAwait);
        TSharedPtr<FRestoreAwaitByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);
        TSharedPtr<FRestoreAwaitByUserIdRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TSharedPtr<Model::FAwait> GetExchangeAwait() const;
        TOptional<FString> GetTimeOffsetToken() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FRestoreAwaitByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FRestoreAwaitByUserIdRequest> FRestoreAwaitByUserIdRequestPtr;
}