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
#include "../Model/CounterReward.h"

namespace Gs2::GlobalCounter::Request
{
    class FUpdateCounterModelMasterRequest;

    class GS2GLOBALCOUNTER_API FUpdateCounterModelMasterRequest final : public TSharedFromThis<FUpdateCounterModelMasterRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> DescriptionValue;
        TOptional<FString> MetadataValue;
        TOptional<int64> PerUserLimitValue;
        TOptional<FString> ScheduleEventIdValue;
        TOptional<int32> MinimumShardCountValue;
        TSharedPtr<TArray<TSharedPtr<Model::FCounterReward>>> RewardsValue;
        
    public:
        
        FUpdateCounterModelMasterRequest();
        FUpdateCounterModelMasterRequest(
            const FUpdateCounterModelMasterRequest& From
        );
        ~FUpdateCounterModelMasterRequest() = default;

        TSharedPtr<FUpdateCounterModelMasterRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FUpdateCounterModelMasterRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FUpdateCounterModelMasterRequest> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FUpdateCounterModelMasterRequest> WithDescription(const TOptional<FString> Description);
        TSharedPtr<FUpdateCounterModelMasterRequest> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FUpdateCounterModelMasterRequest> WithPerUserLimit(const TOptional<int64> PerUserLimit);
        TSharedPtr<FUpdateCounterModelMasterRequest> WithScheduleEventId(const TOptional<FString> ScheduleEventId);
        TSharedPtr<FUpdateCounterModelMasterRequest> WithMinimumShardCount(const TOptional<int32> MinimumShardCount);
        TSharedPtr<FUpdateCounterModelMasterRequest> WithRewards(const TSharedPtr<TArray<TSharedPtr<Model::FCounterReward>>> Rewards);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetCounterName() const;
        TOptional<FString> GetDescription() const;
        TOptional<FString> GetMetadata() const;
        TOptional<int64> GetPerUserLimit() const;
        FString GetPerUserLimitString() const;
        TOptional<FString> GetScheduleEventId() const;
        TOptional<int32> GetMinimumShardCount() const;
        FString GetMinimumShardCountString() const;TSharedPtr<TArray<TSharedPtr<Model::FCounterReward>>> GetRewards() const;

        static TSharedPtr<FUpdateCounterModelMasterRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCounterModelMasterRequest> FUpdateCounterModelMasterRequestPtr;
}