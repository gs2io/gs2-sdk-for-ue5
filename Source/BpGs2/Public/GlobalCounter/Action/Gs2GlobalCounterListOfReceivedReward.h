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
#include "GlobalCounter/Model/Gs2GlobalCounterUser.h"
#include "../../Core/Model/Gs2Error.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2GlobalCounterListOfReceivedReward.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterListOfReceivedRewardSuccessDelegate, const TArray<FGs2GlobalCounterReceivedRewardValue>&, Values, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterListOfReceivedRewardErrorDelegate, const TArray<FGs2GlobalCounterReceivedRewardValue>&, Values, const FGs2Error, Error);

UCLASS()
class BPGS2_API UGs2GlobalCounterListOfReceivedRewardAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2GlobalCounterOwnUser User;

public:
    FString CounterName;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterListOfReceivedRewardSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterListOfReceivedRewardErrorDelegate OnError;

    UGs2GlobalCounterListOfReceivedRewardAsyncFunction(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, DisplayName="Gs2::GlobalCounter::Fetch::ListOfReceivedReward", Category="Game Server Services|GS2-GlobalCounter|Namespace|User|ReceivedReward|Fetch", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2GlobalCounterListOfReceivedRewardAsyncFunction* ListOfReceivedReward(
        UObject* WorldContextObject,
        FGs2GlobalCounterOwnUser User,
        FString CounterName
    );

    virtual void Activate() override;
};