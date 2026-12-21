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

namespace Gs2::SeasonRating::Request
{
    class FGetReceivedSeasonRewardRequest;

    class GS2SEASONRATING_API FGetReceivedSeasonRewardRequest final : public TSharedFromThis<FGetReceivedSeasonRewardRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> AccessTokenValue;
        TOptional<FString> SeasonNameValue;
        
    public:
        
        FGetReceivedSeasonRewardRequest();
        FGetReceivedSeasonRewardRequest(
            const FGetReceivedSeasonRewardRequest& From
        );
        ~FGetReceivedSeasonRewardRequest() = default;

        TSharedPtr<FGetReceivedSeasonRewardRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FGetReceivedSeasonRewardRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FGetReceivedSeasonRewardRequest> WithAccessToken(const TOptional<FString> AccessToken);
        TSharedPtr<FGetReceivedSeasonRewardRequest> WithSeasonName(const TOptional<FString> SeasonName);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetAccessToken() const;
        TOptional<FString> GetSeasonName() const;

        static TSharedPtr<FGetReceivedSeasonRewardRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetReceivedSeasonRewardRequest> FGetReceivedSeasonRewardRequestPtr;
}