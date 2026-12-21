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
    class GS2SEASONRATING_API FReceivedSeasonReward final : public FGs2Object, public TSharedFromThis<FReceivedSeasonReward>
    {
        TOptional<FString> ReceivedSeasonRewardIdValue;
        TOptional<FString> SeasonNameValue;
        TOptional<FString> UserIdValue;
        TOptional<int64> ReceivedAtValue;
        TOptional<int64> RevisionValue;

    public:
        FReceivedSeasonReward();
        FReceivedSeasonReward(
            const FReceivedSeasonReward& From
        );
        virtual ~FReceivedSeasonReward() override = default;

        TSharedPtr<FReceivedSeasonReward> WithReceivedSeasonRewardId(const TOptional<FString> ReceivedSeasonRewardId);
        TSharedPtr<FReceivedSeasonReward> WithSeasonName(const TOptional<FString> SeasonName);
        TSharedPtr<FReceivedSeasonReward> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FReceivedSeasonReward> WithReceivedAt(const TOptional<int64> ReceivedAt);
        TSharedPtr<FReceivedSeasonReward> WithRevision(const TOptional<int64> Revision);

        TOptional<FString> GetReceivedSeasonRewardId() const;
        TOptional<FString> GetSeasonName() const;
        TOptional<FString> GetUserId() const;
        TOptional<int64> GetReceivedAt() const;
        FString GetReceivedAtString() const;
        TOptional<int64> GetRevision() const;
        FString GetRevisionString() const;

        static TOptional<FString> GetRegionFromGrn(const FString Grn);
        static TOptional<FString> GetOwnerIdFromGrn(const FString Grn);
        static TOptional<FString> GetNamespaceNameFromGrn(const FString Grn);
        static TOptional<FString> GetUserIdFromGrn(const FString Grn);
        static TOptional<FString> GetSeasonNameFromGrn(const FString Grn);

        static TSharedPtr<FReceivedSeasonReward> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FReceivedSeasonReward, ESPMode::ThreadSafe> FReceivedSeasonRewardPtr;
}