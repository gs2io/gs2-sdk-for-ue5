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
    class FGetContributionByUserIdRequest;

    class GS2GLOBALCOUNTER_API FGetContributionByUserIdRequest final : public TSharedFromThis<FGetContributionByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> TargetIdValue;
        TOptional<int64> SeasonValue;
        TOptional<FString> TimeOffsetTokenValue;
        
    public:
        
        FGetContributionByUserIdRequest();
        FGetContributionByUserIdRequest(
            const FGetContributionByUserIdRequest& From
        );
        ~FGetContributionByUserIdRequest() = default;

        TSharedPtr<FGetContributionByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FGetContributionByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FGetContributionByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FGetContributionByUserIdRequest> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FGetContributionByUserIdRequest> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FGetContributionByUserIdRequest> WithSeason(const TOptional<int64> Season);
        TSharedPtr<FGetContributionByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TOptional<FString> GetCounterName() const;
        TOptional<FString> GetTargetId() const;
        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;
        TOptional<FString> GetTimeOffsetToken() const;

        static TSharedPtr<FGetContributionByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetContributionByUserIdRequest> FGetContributionByUserIdRequestPtr;
}