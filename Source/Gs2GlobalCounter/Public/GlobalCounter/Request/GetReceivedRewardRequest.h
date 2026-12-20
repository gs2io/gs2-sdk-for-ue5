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

namespace Gs2::GlobalCounter::Request
{
    class FGetReceivedRewardRequest;

    class GS2GLOBALCOUNTER_API FGetReceivedRewardRequest final : public TSharedFromThis<FGetReceivedRewardRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> AccessTokenValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> TargetIdValue;
        TOptional<int64> SeasonValue;
        
    public:
        
        FGetReceivedRewardRequest();
        FGetReceivedRewardRequest(
            const FGetReceivedRewardRequest& From
        );
        ~FGetReceivedRewardRequest() = default;

        TSharedPtr<FGetReceivedRewardRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FGetReceivedRewardRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FGetReceivedRewardRequest> WithAccessToken(const TOptional<FString> AccessToken);
        TSharedPtr<FGetReceivedRewardRequest> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FGetReceivedRewardRequest> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FGetReceivedRewardRequest> WithSeason(const TOptional<int64> Season);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetAccessToken() const;
        TOptional<FString> GetCounterName() const;
        TOptional<FString> GetTargetId() const;
        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;

        static TSharedPtr<FGetReceivedRewardRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetReceivedRewardRequest> FGetReceivedRewardRequestPtr;
}