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
#include "Chat/Domain/Model/Gs2ChatEzPostBanGameSessionDomain.h"
#include "Core/BpGs2Constant.h"
#include "Gs2ChatPostBan.generated.h"

USTRUCT(BlueprintType)
struct FGs2ChatOwnPostBan
{
    GENERATED_BODY()

    Gs2::UE5::Chat::Domain::Model::FEzPostBanGameSessionDomainPtr Value = nullptr;
};

USTRUCT(BlueprintType)
struct FGs2ChatPostBanValue
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString Name = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString RoomName = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 ReleaseAt = 0;
};

inline FGs2ChatPostBanValue EzPostBanToFGs2ChatPostBanValue(
    const Gs2::UE5::Chat::Model::FEzPostBanPtr Model
)
{
    FGs2ChatPostBanValue Value;
    if (Model == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2ChatPostBanFunctionLibrary::EzPostBanToFGs2ChatPostBanValue] Model parameter specification is missing."))
        return Value;
    }
    Value.Name = Model->GetName() ? *Model->GetName() : "";
    Value.RoomName = Model->GetRoomName() ? *Model->GetRoomName() : "";
    Value.ReleaseAt = Model->GetReleaseAt() ? *Model->GetReleaseAt() : 0;
    return Value;
}

inline Gs2::UE5::Chat::Model::FEzPostBanPtr FGs2ChatPostBanValueToEzPostBan(
    const FGs2ChatPostBanValue Model
)
{
    return MakeShared<Gs2::UE5::Chat::Model::FEzPostBan>()
        ->WithName(Model.Name)
        ->WithRoomName(Model.RoomName)
        ->WithReleaseAt(Model.ReleaseAt);
}

UCLASS()
class BPGS2_API UGs2ChatPostBanFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
};