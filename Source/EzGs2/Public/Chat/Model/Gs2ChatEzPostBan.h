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
#include "Chat/Model/PostBan.h"

namespace Gs2::UE5::Chat::Model
{
	class EZGS2_API FEzPostBan final : public TSharedFromThis<FEzPostBan>
	{
        TOptional<FString> NameValue;
        TOptional<FString> RoomNameValue;
        TOptional<int64> ReleaseAtValue;

	public:
        TSharedPtr<FEzPostBan> WithName(const TOptional<FString> Name);
        TSharedPtr<FEzPostBan> WithRoomName(const TOptional<FString> RoomName);
        TSharedPtr<FEzPostBan> WithReleaseAt(const TOptional<int64> ReleaseAt);

        TOptional<FString> GetName() const;

        TOptional<FString> GetRoomName() const;

        TOptional<int64> GetReleaseAt() const;
        FString GetReleaseAtString() const;

        Gs2::Chat::Model::FPostBanPtr ToModel() const;
        static TSharedPtr<FEzPostBan> FromModel(Gs2::Chat::Model::FPostBanPtr Model);
    };
    typedef TSharedPtr<FEzPostBan> FEzPostBanPtr;
}