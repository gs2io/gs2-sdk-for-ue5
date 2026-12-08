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

#include "Chat/Model/Gs2ChatEzPostBan.h"

namespace Gs2::UE5::Chat::Model
{

    TSharedPtr<FEzPostBan> FEzPostBan::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FEzPostBan> FEzPostBan::WithRoomName(
        const TOptional<FString> RoomName
    )
    {
        this->RoomNameValue = RoomName;
        return SharedThis(this);
    }

    TSharedPtr<FEzPostBan> FEzPostBan::WithReleaseAt(
        const TOptional<int64> ReleaseAt
    )
    {
        this->ReleaseAtValue = ReleaseAt;
        return SharedThis(this);
    }
    TOptional<FString> FEzPostBan::GetName() const
    {
        return NameValue;
    }
    TOptional<FString> FEzPostBan::GetRoomName() const
    {
        return RoomNameValue;
    }
    TOptional<int64> FEzPostBan::GetReleaseAt() const
    {
        return ReleaseAtValue;
    }

    FString FEzPostBan::GetReleaseAtString() const
    {
        if (!ReleaseAtValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), ReleaseAtValue.GetValue());
    }

    Gs2::Chat::Model::FPostBanPtr FEzPostBan::ToModel() const
    {
        return MakeShared<Gs2::Chat::Model::FPostBan>()
            ->WithName(NameValue)
            ->WithRoomName(RoomNameValue)
            ->WithReleaseAt(ReleaseAtValue);
    }

    TSharedPtr<FEzPostBan> FEzPostBan::FromModel(const Gs2::Chat::Model::FPostBanPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzPostBan>()
            ->WithName(Model->GetName())
            ->WithRoomName(Model->GetRoomName())
            ->WithReleaseAt(Model->GetReleaseAt());
    }
}