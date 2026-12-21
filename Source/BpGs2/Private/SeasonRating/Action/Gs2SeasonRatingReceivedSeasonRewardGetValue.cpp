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

#include "SeasonRating/Action/Gs2SeasonRatingReceivedSeasonRewardGetValue.h"
#include "Core/BpGs2Constant.h"

UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction::UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction* UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction::ReceivedSeasonRewardGetValue(
    UObject* WorldContextObject,
    FGs2SeasonRatingOwnReceivedSeasonReward ReceivedSeasonReward
)
{
    UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction* Action = NewObject<UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (ReceivedSeasonReward.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction::ReceivedSeasonRewardGetValue] ReceivedSeasonReward parameter specification is missing."))
        return Action;
    }
    Action->ReceivedSeasonReward = ReceivedSeasonReward;
    return Action;
}

void UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction::Activate()
{
    auto Future = ReceivedSeasonReward.Value->Model();
    Future->GetTask().OnSuccessDelegate().BindLambda([&](const auto Result)
    {
        auto ReturnValue = EzReceivedSeasonRewardToFGs2SeasonRatingReceivedSeasonRewardValue(Result);
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnValue, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](const auto Error)
    {
        FGs2SeasonRatingReceivedSeasonRewardValue ReturnReceivedSeasonReward;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnReceivedSeasonReward, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}