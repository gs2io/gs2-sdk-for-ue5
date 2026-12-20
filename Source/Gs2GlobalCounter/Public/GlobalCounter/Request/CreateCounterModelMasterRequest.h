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
    class FCreateCounterModelMasterRequest;

    class GS2GLOBALCOUNTER_API FCreateCounterModelMasterRequest final : public TSharedFromThis<FCreateCounterModelMasterRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> NameValue;
        TOptional<FString> DescriptionValue;
        TOptional<FString> MetadataValue;
        TOptional<int64> PerUserLimitValue;
        TOptional<FString> ScheduleEventIdValue;
        TOptional<int32> MinimumShardCountValue;
        TSharedPtr<TArray<TSharedPtr<Model::FCounterReward>>> RewardsValue;
        
    public:
        
        FCreateCounterModelMasterRequest();
        FCreateCounterModelMasterRequest(
            const FCreateCounterModelMasterRequest& From
        );
        ~FCreateCounterModelMasterRequest() = default;

        TSharedPtr<FCreateCounterModelMasterRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FCreateCounterModelMasterRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FCreateCounterModelMasterRequest> WithName(const TOptional<FString> Name);
        TSharedPtr<FCreateCounterModelMasterRequest> WithDescription(const TOptional<FString> Description);
        TSharedPtr<FCreateCounterModelMasterRequest> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FCreateCounterModelMasterRequest> WithPerUserLimit(const TOptional<int64> PerUserLimit);
        TSharedPtr<FCreateCounterModelMasterRequest> WithScheduleEventId(const TOptional<FString> ScheduleEventId);
        TSharedPtr<FCreateCounterModelMasterRequest> WithMinimumShardCount(const TOptional<int32> MinimumShardCount);
        TSharedPtr<FCreateCounterModelMasterRequest> WithRewards(const TSharedPtr<TArray<TSharedPtr<Model::FCounterReward>>> Rewards);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetName() const;
        TOptional<FString> GetDescription() const;
        TOptional<FString> GetMetadata() const;
        TOptional<int64> GetPerUserLimit() const;
        FString GetPerUserLimitString() const;
        TOptional<FString> GetScheduleEventId() const;
        TOptional<int32> GetMinimumShardCount() const;
        FString GetMinimumShardCountString() const;TSharedPtr<TArray<TSharedPtr<Model::FCounterReward>>> GetRewards() const;

        static TSharedPtr<FCreateCounterModelMasterRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FCreateCounterModelMasterRequest> FCreateCounterModelMasterRequestPtr;
}