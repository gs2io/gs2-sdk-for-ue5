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

namespace Gs2::Chat::Model
{
    class GS2CHAT_API FPostBan final : public FGs2Object, public TSharedFromThis<FPostBan>
    {
        TOptional<FString> PostBanIdValue;
        TOptional<FString> NameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> RoomNameValue;
        TOptional<FString> ReasonValue;
        TOptional<int64> ReleaseAtValue;
        TOptional<int64> CreatedAtValue;
        TOptional<int64> RevisionValue;

    public:
        FPostBan();
        FPostBan(
            const FPostBan& From
        );
        virtual ~FPostBan() override = default;

        TSharedPtr<FPostBan> WithPostBanId(const TOptional<FString> PostBanId);
        TSharedPtr<FPostBan> WithName(const TOptional<FString> Name);
        TSharedPtr<FPostBan> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FPostBan> WithRoomName(const TOptional<FString> RoomName);
        TSharedPtr<FPostBan> WithReason(const TOptional<FString> Reason);
        TSharedPtr<FPostBan> WithReleaseAt(const TOptional<int64> ReleaseAt);
        TSharedPtr<FPostBan> WithCreatedAt(const TOptional<int64> CreatedAt);
        TSharedPtr<FPostBan> WithRevision(const TOptional<int64> Revision);

        TOptional<FString> GetPostBanId() const;
        TOptional<FString> GetName() const;
        TOptional<FString> GetUserId() const;
        TOptional<FString> GetRoomName() const;
        TOptional<FString> GetReason() const;
        TOptional<int64> GetReleaseAt() const;
        FString GetReleaseAtString() const;
        TOptional<int64> GetCreatedAt() const;
        FString GetCreatedAtString() const;
        TOptional<int64> GetRevision() const;
        FString GetRevisionString() const;

        static TOptional<FString> GetRegionFromGrn(const FString Grn);
        static TOptional<FString> GetOwnerIdFromGrn(const FString Grn);
        static TOptional<FString> GetNamespaceNameFromGrn(const FString Grn);
        static TOptional<FString> GetUserIdFromGrn(const FString Grn);
        static TOptional<FString> GetPostBanNameFromGrn(const FString Grn);

        static TSharedPtr<FPostBan> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FPostBan, ESPMode::ThreadSafe> FPostBanPtr;
}