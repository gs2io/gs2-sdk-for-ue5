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
#include "../Model/Config.h"

namespace Gs2::SeasonRating::Request
{
    class FReceiveSeasonRewardRequest;

    class GS2SEASONRATING_API FReceiveSeasonRewardRequest final : public TSharedFromThis<FReceiveSeasonRewardRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> AccessTokenValue;
        TOptional<FString> SeasonNameValue;
        TSharedPtr<TArray<TSharedPtr<Model::FConfig>>> ConfigValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FReceiveSeasonRewardRequest();
        FReceiveSeasonRewardRequest(
            const FReceiveSeasonRewardRequest& From
        );
        ~FReceiveSeasonRewardRequest() = default;

        TSharedPtr<FReceiveSeasonRewardRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FReceiveSeasonRewardRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FReceiveSeasonRewardRequest> WithAccessToken(const TOptional<FString> AccessToken);
        TSharedPtr<FReceiveSeasonRewardRequest> WithSeasonName(const TOptional<FString> SeasonName);
        TSharedPtr<FReceiveSeasonRewardRequest> WithConfig(const TSharedPtr<TArray<TSharedPtr<Model::FConfig>>> Config);
        TSharedPtr<FReceiveSeasonRewardRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetAccessToken() const;
        TOptional<FString> GetSeasonName() const;TSharedPtr<TArray<TSharedPtr<Model::FConfig>>> GetConfig() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FReceiveSeasonRewardRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FReceiveSeasonRewardRequest> FReceiveSeasonRewardRequestPtr;
}