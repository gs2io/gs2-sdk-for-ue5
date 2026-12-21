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

#include "SeasonRating/Action/Gs2SeasonRatingListOfReceivedSeasonReward.h"
#include "SeasonRating/Model/Gs2SeasonRatingReceivedSeasonReward.h"
#include "Core/BpGs2Constant.h"

UGs2SeasonRatingListOfReceivedSeasonRewardAsyncFunction::UGs2SeasonRatingListOfReceivedSeasonRewardAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2SeasonRatingListOfReceivedSeasonRewardAsyncFunction* UGs2SeasonRatingListOfReceivedSeasonRewardAsyncFunction::ListOfReceivedSeasonReward(
    UObject* WorldContextObject,
    FGs2SeasonRatingOwnUser User
)
{
    UGs2SeasonRatingListOfReceivedSeasonRewardAsyncFunction* Action = NewObject<UGs2SeasonRatingListOfReceivedSeasonRewardAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2SeasonRatingListOfReceivedSeasonRewardAsyncFunction::ListOfReceivedSeasonReward] User parameter specification is missing."))
        return Action;
    }
    Action->User = User;
    return Action;
}

void UGs2SeasonRatingListOfReceivedSeasonRewardAsyncFunction::Activate()
{
    TArray<FGs2SeasonRatingReceivedSeasonRewardValue> ReturnReceivedSeasonRewards;
    FGs2Error ReturnError;

    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2SeasonRatingListOfReceivedSeasonRewardAsyncFunction::Activate] User parameter specification is missing."))
        return;
    }
    const auto It = User.Value->ReceivedSeasonRewards(
    );
    for (auto v : *It)
    {
        ReturnReceivedSeasonRewards.Add(EzReceivedSeasonRewardToFGs2SeasonRatingReceivedSeasonRewardValue(v->Current()));
    }
    OnSuccess.Broadcast(ReturnReceivedSeasonRewards, ReturnError);
}