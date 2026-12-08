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

namespace Gs2::Chat::Request
{
    class FAddPostBanByUserIdRequest;

    class GS2CHAT_API FAddPostBanByUserIdRequest final : public TSharedFromThis<FAddPostBanByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TOptional<FString> RoomNameValue;
        TOptional<FString> ReasonValue;
        TOptional<int64> ReleaseAtValue;
        TOptional<FString> TimeOffsetTokenValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FAddPostBanByUserIdRequest();
        FAddPostBanByUserIdRequest(
            const FAddPostBanByUserIdRequest& From
        );
        ~FAddPostBanByUserIdRequest() = default;

        TSharedPtr<FAddPostBanByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FAddPostBanByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FAddPostBanByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FAddPostBanByUserIdRequest> WithRoomName(const TOptional<FString> RoomName);
        TSharedPtr<FAddPostBanByUserIdRequest> WithReason(const TOptional<FString> Reason);
        TSharedPtr<FAddPostBanByUserIdRequest> WithReleaseAt(const TOptional<int64> ReleaseAt);
        TSharedPtr<FAddPostBanByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);
        TSharedPtr<FAddPostBanByUserIdRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TOptional<FString> GetRoomName() const;
        TOptional<FString> GetReason() const;
        TOptional<int64> GetReleaseAt() const;
        FString GetReleaseAtString() const;
        TOptional<FString> GetTimeOffsetToken() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FAddPostBanByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FAddPostBanByUserIdRequest> FAddPostBanByUserIdRequestPtr;
}