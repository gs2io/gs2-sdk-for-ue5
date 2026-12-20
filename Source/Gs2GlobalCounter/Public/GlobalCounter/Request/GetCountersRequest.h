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
    class FGetCountersRequest;

    class GS2GLOBALCOUNTER_API FGetCountersRequest final : public TSharedFromThis<FGetCountersRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> CounterNameValue;
        TSharedPtr<TArray<FString>> TargetIdsValue;
        TOptional<int64> SeasonValue;
        
    public:
        
        FGetCountersRequest();
        FGetCountersRequest(
            const FGetCountersRequest& From
        );
        ~FGetCountersRequest() = default;

        TSharedPtr<FGetCountersRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FGetCountersRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FGetCountersRequest> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FGetCountersRequest> WithTargetIds(
            const TSharedPtr<TArray<FString>> TargetIds);
        TSharedPtr<FGetCountersRequest> WithSeason(const TOptional<int64> Season);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetCounterName() const;
        TSharedPtr<TArray<FString>> GetTargetIds() const;
        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;

        static TSharedPtr<FGetCountersRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetCountersRequest> FGetCountersRequestPtr;
}