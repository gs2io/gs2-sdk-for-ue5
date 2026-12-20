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
#include "GlobalCounter/Model/Gs2GlobalCounterReceivedReward.h"
#include "GlobalCounter/Model/Gs2GlobalCounterReceivedReward.h"
#include "../../Core/Model/Gs2Error.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2GlobalCounterReceivedRewardGetValue.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterReceivedRewardGetValueSuccessDelegate, FGs2GlobalCounterReceivedRewardValue, Value, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterReceivedRewardGetValueErrorDelegate, FGs2GlobalCounterReceivedRewardValue, Value, const FGs2Error, Error);

UCLASS()
class BPGS2_API UGs2GlobalCounterReceivedRewardGetValueAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2GlobalCounterOwnReceivedReward ReceivedReward;

public:

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterReceivedRewardGetValueSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterReceivedRewardGetValueErrorDelegate OnError;

    UGs2GlobalCounterReceivedRewardGetValueAsyncFunction(const FObjectInitializer& ObjectInitializer);

    UFUNCTION(BlueprintCallable, DisplayName="Gs2::GlobalCounter::Fetch::GetValueOfReceivedReward", Category="Game Server Services|GS2-GlobalCounter|Namespace|User|ReceivedReward|Fetch", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2GlobalCounterReceivedRewardGetValueAsyncFunction* ReceivedRewardGetValue(
        UObject* WorldContextObject,
        FGs2GlobalCounterOwnReceivedReward ReceivedReward
    );

    virtual void Activate() override;
};