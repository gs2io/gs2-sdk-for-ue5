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
    class FGetCounterRequest;

    class GS2GLOBALCOUNTER_API FGetCounterRequest final : public TSharedFromThis<FGetCounterRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> TargetIdValue;
        TOptional<int64> SeasonValue;
        
    public:
        
        FGetCounterRequest();
        FGetCounterRequest(
            const FGetCounterRequest& From
        );
        ~FGetCounterRequest() = default;

        TSharedPtr<FGetCounterRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FGetCounterRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FGetCounterRequest> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FGetCounterRequest> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FGetCounterRequest> WithSeason(const TOptional<int64> Season);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetCounterName() const;
        TOptional<FString> GetTargetId() const;
        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;

        static TSharedPtr<FGetCounterRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetCounterRequest> FGetCounterRequestPtr;
}