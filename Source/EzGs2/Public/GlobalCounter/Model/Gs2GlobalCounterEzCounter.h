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
#include "GlobalCounter/Model/Counter.h"

namespace Gs2::UE5::GlobalCounter::Model
{
	class EZGS2_API FEzCounter final : public TSharedFromThis<FEzCounter>
	{
        TOptional<FString> CounterIdValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> TargetIdValue;
        TOptional<int64> SeasonValue;
        TOptional<int64> ValueValue;
        TOptional<int64> UpdatedAtValue;

	public:
        TSharedPtr<FEzCounter> WithCounterId(const TOptional<FString> CounterId);
        TSharedPtr<FEzCounter> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FEzCounter> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FEzCounter> WithSeason(const TOptional<int64> Season);
        TSharedPtr<FEzCounter> WithValue(const TOptional<int64> Value);
        TSharedPtr<FEzCounter> WithUpdatedAt(const TOptional<int64> UpdatedAt);

        TOptional<FString> GetCounterId() const;

        TOptional<FString> GetCounterName() const;

        TOptional<FString> GetTargetId() const;

        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;

        TOptional<int64> GetValue() const;
        FString GetValueString() const;

        TOptional<int64> GetUpdatedAt() const;
        FString GetUpdatedAtString() const;

        Gs2::GlobalCounter::Model::FCounterPtr ToModel() const;
        static TSharedPtr<FEzCounter> FromModel(Gs2::GlobalCounter::Model::FCounterPtr Model);
    };
    typedef TSharedPtr<FEzCounter> FEzCounterPtr;
}