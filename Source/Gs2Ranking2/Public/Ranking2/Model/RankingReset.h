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
#include "Core/Gs2Object.h"

namespace Gs2::Ranking2::Model
{
    class GS2RANKING2_API FRankingReset final : public FGs2Object, public TSharedFromThis<FRankingReset>
    {
        TOptional<FString> RankingTypeValue;
        TOptional<FString> RankingNameValue;
        TOptional<int64> SeasonValue;
        TOptional<int64> ResetAtValue;

    public:
        FRankingReset();
        FRankingReset(
            const FRankingReset& From
        );
        virtual ~FRankingReset() override = default;

        TSharedPtr<FRankingReset> WithRankingType(const TOptional<FString> RankingType);
        TSharedPtr<FRankingReset> WithRankingName(const TOptional<FString> RankingName);
        TSharedPtr<FRankingReset> WithSeason(const TOptional<int64> Season);
        TSharedPtr<FRankingReset> WithResetAt(const TOptional<int64> ResetAt);

        TOptional<FString> GetRankingType() const;
        TOptional<FString> GetRankingName() const;
        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;
        TOptional<int64> GetResetAt() const;
        FString GetResetAtString() const;


        static TSharedPtr<FRankingReset> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FRankingReset, ESPMode::ThreadSafe> FRankingResetPtr;
}