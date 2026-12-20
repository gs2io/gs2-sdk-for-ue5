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

namespace Gs2::GlobalCounter::Model
{
    class GS2GLOBALCOUNTER_API FCounter final : public FGs2Object, public TSharedFromThis<FCounter>
    {
        TOptional<FString> CounterIdValue;
        TOptional<FString> CounterNameValue;
        TOptional<FString> TargetIdValue;
        TOptional<int64> SeasonValue;
        TOptional<int64> ValueValue;
        TOptional<int64> CreatedAtValue;
        TOptional<int64> UpdatedAtValue;
        TOptional<int64> RevisionValue;

    public:
        FCounter();
        FCounter(
            const FCounter& From
        );
        virtual ~FCounter() override = default;

        TSharedPtr<FCounter> WithCounterId(const TOptional<FString> CounterId);
        TSharedPtr<FCounter> WithCounterName(const TOptional<FString> CounterName);
        TSharedPtr<FCounter> WithTargetId(const TOptional<FString> TargetId);
        TSharedPtr<FCounter> WithSeason(const TOptional<int64> Season);
        TSharedPtr<FCounter> WithValue(const TOptional<int64> Value);
        TSharedPtr<FCounter> WithCreatedAt(const TOptional<int64> CreatedAt);
        TSharedPtr<FCounter> WithUpdatedAt(const TOptional<int64> UpdatedAt);
        TSharedPtr<FCounter> WithRevision(const TOptional<int64> Revision);

        TOptional<FString> GetCounterId() const;
        TOptional<FString> GetCounterName() const;
        TOptional<FString> GetTargetId() const;
        TOptional<int64> GetSeason() const;
        FString GetSeasonString() const;
        TOptional<int64> GetValue() const;
        FString GetValueString() const;
        TOptional<int64> GetCreatedAt() const;
        FString GetCreatedAtString() const;
        TOptional<int64> GetUpdatedAt() const;
        FString GetUpdatedAtString() const;
        TOptional<int64> GetRevision() const;
        FString GetRevisionString() const;

        static TOptional<FString> GetRegionFromGrn(const FString Grn);
        static TOptional<FString> GetOwnerIdFromGrn(const FString Grn);
        static TOptional<FString> GetNamespaceNameFromGrn(const FString Grn);
        static TOptional<FString> GetCounterNameFromGrn(const FString Grn);
        static TOptional<FString> GetTargetIdFromGrn(const FString Grn);
        static TOptional<FString> GetSeasonFromGrn(const FString Grn);

        static TSharedPtr<FCounter> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FCounter, ESPMode::ThreadSafe> FCounterPtr;
}