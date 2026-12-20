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
#include "GlobalCounter/Model/Contribution.h"

namespace Gs2::UE5::GlobalCounter::Model
{
	class EZGS2_API FEzContribution final : public TSharedFromThis<FEzContribution>
	{
        TOptional<FString> CounterNameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> TargetIdValue;
        TOptional<int64> SeasonValue;
        TOptional<int64> ValueValue;

	public:
        TSharedPtr<FEzContribution> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FEzContribution> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FEzContribution> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FEzContribution> WithSeason(const TOptional<int64> Season);
        TSharedPtr<FEzContribution> WithValue(const TOptional<int64> Value);

        TOptional<FString> GetCounterName() const;

        TOptional<FString> GetUserId() const;

        TOptional<FString> GetTargetId() const;

        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;

        TOptional<int64> GetValue() const;
        FString GetValueString() const;

        Gs2::GlobalCounter::Model::FContributionPtr ToModel() const;
        static TSharedPtr<FEzContribution> FromModel(Gs2::GlobalCounter::Model::FContributionPtr Model);
    };
    typedef TSharedPtr<FEzContribution> FEzContributionPtr;
}