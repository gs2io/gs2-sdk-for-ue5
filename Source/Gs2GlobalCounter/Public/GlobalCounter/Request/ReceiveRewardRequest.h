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

namespace Gs2::GlobalCounter::Request
{
    class FReceiveRewardRequest;

    class GS2GLOBALCOUNTER_API FReceiveRewardRequest final : public TSharedFromThis<FReceiveRewardRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> AccessTokenValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> TargetIdValue;
        TOptional<int64> ThresholdValue;
        TSharedPtr<TArray<TSharedPtr<Model::FConfig>>> ConfigValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FReceiveRewardRequest();
        FReceiveRewardRequest(
            const FReceiveRewardRequest& From
        );
        ~FReceiveRewardRequest() = default;

        TSharedPtr<FReceiveRewardRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FReceiveRewardRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FReceiveRewardRequest> WithAccessToken(const TOptional<FString> AccessToken);
        TSharedPtr<FReceiveRewardRequest> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FReceiveRewardRequest> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FReceiveRewardRequest> WithThreshold(const TOptional<int64> Threshold);
        TSharedPtr<FReceiveRewardRequest> WithConfig(const TSharedPtr<TArray<TSharedPtr<Model::FConfig>>> Config);
        TSharedPtr<FReceiveRewardRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetAccessToken() const;
        TOptional<FString> GetCounterName() const;
        TOptional<FString> GetTargetId() const;
        TOptional<int64> GetThreshold() const;
        FString GetThresholdString() const;TSharedPtr<TArray<TSharedPtr<Model::FConfig>>> GetConfig() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FReceiveRewardRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FReceiveRewardRequest> FReceiveRewardRequestPtr;
}