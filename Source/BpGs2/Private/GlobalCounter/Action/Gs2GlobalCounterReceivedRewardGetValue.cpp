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

#include "GlobalCounter/Action/Gs2GlobalCounterReceivedRewardGetValue.h"
#include "Core/BpGs2Constant.h"

UGs2GlobalCounterReceivedRewardGetValueAsyncFunction::UGs2GlobalCounterReceivedRewardGetValueAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2GlobalCounterReceivedRewardGetValueAsyncFunction* UGs2GlobalCounterReceivedRewardGetValueAsyncFunction::ReceivedRewardGetValue(
    UObject* WorldContextObject,
    FGs2GlobalCounterOwnReceivedReward ReceivedReward
)
{
    UGs2GlobalCounterReceivedRewardGetValueAsyncFunction* Action = NewObject<UGs2GlobalCounterReceivedRewardGetValueAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (ReceivedReward.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterReceivedRewardGetValueAsyncFunction::ReceivedRewardGetValue] ReceivedReward parameter specification is missing."))
        return Action;
    }
    Action->ReceivedReward = ReceivedReward;
    return Action;
}

void UGs2GlobalCounterReceivedRewardGetValueAsyncFunction::Activate()
{
    auto Future = ReceivedReward.Value->Model();
    Future->GetTask().OnSuccessDelegate().BindLambda([&](const auto Result)
    {
        auto ReturnValue = EzReceivedRewardToFGs2GlobalCounterReceivedRewardValue(Result);
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnValue, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](const auto Error)
    {
        FGs2GlobalCounterReceivedRewardValue ReturnReceivedReward;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnReceivedReward, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}