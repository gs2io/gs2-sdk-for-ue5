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

namespace Gs2::Account::Model
{
    class GS2ACCOUNT_API FRevocationResult final : public FGs2Object, public TSharedFromThis<FRevocationResult>
    {
        TOptional<FString> RevocationResultIdValue;
        TOptional<FString> ScheduleKeyValue;
        TOptional<FString> UserIdValue;
        TOptional<int32> TypeValue;
        TOptional<FString> TriggerValue;
        TOptional<FString> StatusValue;
        TOptional<FString> ReasonValue;
        TOptional<int32> AttemptsValue;
        TOptional<int64> RequestedAtValue;
        TOptional<int64> CreatedAtValue;
        TOptional<int64> RevisionValue;

    public:
        FRevocationResult();
        FRevocationResult(
            const FRevocationResult& From
        );
        virtual ~FRevocationResult() override = default;

        TSharedPtr<FRevocationResult> WithRevocationResultId(const TOptional<FString> RevocationResultId);
        TSharedPtr<FRevocationResult> WithScheduleKey(const TOptional<FString> ScheduleKey);
        TSharedPtr<FRevocationResult> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FRevocationResult> WithType(const TOptional<int32> Type);
        TSharedPtr<FRevocationResult> WithTrigger(const TOptional<FString> Trigger);
        TSharedPtr<FRevocationResult> WithStatus(const TOptional<FString> Status);
        TSharedPtr<FRevocationResult> WithReason(const TOptional<FString> Reason);
        TSharedPtr<FRevocationResult> WithAttempts(const TOptional<int32> Attempts);
        TSharedPtr<FRevocationResult> WithRequestedAt(const TOptional<int64> RequestedAt);
        TSharedPtr<FRevocationResult> WithCreatedAt(const TOptional<int64> CreatedAt);
        TSharedPtr<FRevocationResult> WithRevision(const TOptional<int64> Revision);

        TOptional<FString> GetRevocationResultId() const;
        TOptional<FString> GetScheduleKey() const;
        TOptional<FString> GetUserId() const;
        TOptional<int32> GetType() const;
        FString GetTypeString() const;
        TOptional<FString> GetTrigger() const;
        TOptional<FString> GetStatus() const;
        TOptional<FString> GetReason() const;
        TOptional<int32> GetAttempts() const;
        FString GetAttemptsString() const;
        TOptional<int64> GetRequestedAt() const;
        FString GetRequestedAtString() const;
        TOptional<int64> GetCreatedAt() const;
        FString GetCreatedAtString() const;
        TOptional<int64> GetRevision() const;
        FString GetRevisionString() const;

        static TOptional<FString> GetRegionFromGrn(const FString Grn);
        static TOptional<FString> GetOwnerIdFromGrn(const FString Grn);
        static TOptional<FString> GetNamespaceNameFromGrn(const FString Grn);
        static TOptional<FString> GetScheduleKeyFromGrn(const FString Grn);

        static TSharedPtr<FRevocationResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FRevocationResult, ESPMode::ThreadSafe> FRevocationResultPtr;
}