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

namespace Gs2::SeasonRating::Model
{
    class GS2SEASONRATING_API FParticipation final : public FGs2Object, public TSharedFromThis<FParticipation>
    {
        TOptional<FString> ParticipationIdValue;
        TOptional<FString> SeasonNameValue;
        TOptional<FString> UserIdValue;
        TOptional<int64> CreatedAtValue;
        TOptional<int64> RevisionValue;

    public:
        FParticipation();
        FParticipation(
            const FParticipation& From
        );
        virtual ~FParticipation() override = default;

        TSharedPtr<FParticipation> WithParticipationId(const TOptional<FString> ParticipationId);
        TSharedPtr<FParticipation> WithSeasonName(const TOptional<FString> SeasonName);
        TSharedPtr<FParticipation> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FParticipation> WithCreatedAt(const TOptional<int64> CreatedAt);
        TSharedPtr<FParticipation> WithRevision(const TOptional<int64> Revision);

        TOptional<FString> GetParticipationId() const;
        TOptional<FString> GetSeasonName() const;
        TOptional<FString> GetUserId() const;
        TOptional<int64> GetCreatedAt() const;
        FString GetCreatedAtString() const;
        TOptional<int64> GetRevision() const;
        FString GetRevisionString() const;

        static TOptional<FString> GetRegionFromGrn(const FString Grn);
        static TOptional<FString> GetOwnerIdFromGrn(const FString Grn);
        static TOptional<FString> GetNamespaceNameFromGrn(const FString Grn);
        static TOptional<FString> GetUserIdFromGrn(const FString Grn);
        static TOptional<FString> GetSeasonNameFromGrn(const FString Grn);

        static TSharedPtr<FParticipation> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FParticipation, ESPMode::ThreadSafe> FParticipationPtr;
}