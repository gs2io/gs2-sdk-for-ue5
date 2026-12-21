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
    class FGetReceivedSeasonRewardByUserIdRequest;

    class GS2SEASONRATING_API FGetReceivedSeasonRewardByUserIdRequest final : public TSharedFromThis<FGetReceivedSeasonRewardByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> SeasonNameValue;
        TOptional<FString> TimeOffsetTokenValue;
        
    public:
        
        FGetReceivedSeasonRewardByUserIdRequest();
        FGetReceivedSeasonRewardByUserIdRequest(
            const FGetReceivedSeasonRewardByUserIdRequest& From
        );
        ~FGetReceivedSeasonRewardByUserIdRequest() = default;

        TSharedPtr<FGetReceivedSeasonRewardByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FGetReceivedSeasonRewardByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FGetReceivedSeasonRewardByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FGetReceivedSeasonRewardByUserIdRequest> WithSeasonName(const TOptional<FString> SeasonName);
        TSharedPtr<FGetReceivedSeasonRewardByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TOptional<FString> GetSeasonName() const;
        TOptional<FString> GetTimeOffsetToken() const;

        static TSharedPtr<FGetReceivedSeasonRewardByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetReceivedSeasonRewardByUserIdRequest> FGetReceivedSeasonRewardByUserIdRequestPtr;
}