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

namespace Gs2::Ranking2::Request
{
    class FResetRankingRequest;

    class GS2RANKING2_API FResetRankingRequest final : public TSharedFromThis<FResetRankingRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> RankingTypeValue;
        TOptional<FString> RankingNameValue;
        TOptional<int64> SeasonValue;
        
    public:
        
        FResetRankingRequest();
        FResetRankingRequest(
            const FResetRankingRequest& From
        );
        ~FResetRankingRequest() = default;

        TSharedPtr<FResetRankingRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FResetRankingRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FResetRankingRequest> WithRankingType(const TOptional<FString> RankingType);
        TSharedPtr<FResetRankingRequest> WithRankingName(const TOptional<FString> RankingName);
        TSharedPtr<FResetRankingRequest> WithSeason(const TOptional<int64> Season);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetRankingType() const;
        TOptional<FString> GetRankingName() const;
        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;

        static TSharedPtr<FResetRankingRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FResetRankingRequest> FResetRankingRequestPtr;
}