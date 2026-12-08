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
#include "Chat/Model/Gs2ChatUser.h"
#include "../../Core/Model/Gs2Error.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2ChatListOfPostBan.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2ChatListOfPostBanSuccessDelegate, const TArray<FGs2ChatPostBanValue>&, Values, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2ChatListOfPostBanErrorDelegate, const TArray<FGs2ChatPostBanValue>&, Values, const FGs2Error, Error);

UCLASS()
class BPGS2_API UGs2ChatListOfPostBanAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2ChatOwnUser User;

public:

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2ChatListOfPostBanSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2ChatListOfPostBanErrorDelegate OnError;

    UGs2ChatListOfPostBanAsyncFunction(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, DisplayName="Gs2::Chat::Fetch::ListOfPostBan", Category="Game Server Services|GS2-Chat|Namespace|User|PostBan|Fetch", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2ChatListOfPostBanAsyncFunction* ListOfPostBan(
        UObject* WorldContextObject,
        FGs2ChatOwnUser User
    );

    virtual void Activate() override;
};