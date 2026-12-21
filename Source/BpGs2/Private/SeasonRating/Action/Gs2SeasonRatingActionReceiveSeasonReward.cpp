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

#include "SeasonRating/Action/Gs2SeasonRatingActionReceiveSeasonReward.h"
#include "Core/BpGs2Constant.h"

UGs2SeasonRatingReceiveSeasonRewardAsyncFunction::UGs2SeasonRatingReceiveSeasonRewardAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2SeasonRatingReceiveSeasonRewardAsyncFunction* UGs2SeasonRatingReceiveSeasonRewardAsyncFunction::ReceiveSeasonReward(
    UObject* WorldContextObject,
    FGs2SeasonRatingOwnReceivedSeasonReward ReceivedSeasonReward,
    TArray<FGs2SeasonRatingConfig> Config
)
{
    UGs2SeasonRatingReceiveSeasonRewardAsyncFunction* Action = NewObject<UGs2SeasonRatingReceiveSeasonRewardAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (ReceivedSeasonReward.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2SeasonRatingReceiveSeasonRewardAsyncFunction::ReceiveSeasonReward] ReceivedSeasonReward parameter specification is missing."))
        return Action;
    }
    Action->ReceivedSeasonReward = ReceivedSeasonReward;
    Action->Config = Config;
    return Action;
}

void UGs2SeasonRatingReceiveSeasonRewardAsyncFunction::Activate()
{
    if (ReceivedSeasonReward.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2SeasonRatingReceiveSeasonRewardAsyncFunction] ReceivedSeasonReward parameter specification is missing."))
        return;
    }

    auto Future = ReceivedSeasonReward.Value->ReceiveSeasonReward(
        [&]
        {
            TArray<Gs2::UE5::SeasonRating::Model::FEzConfigPtr> r;
            for (auto v : Config)
            {
                r.Add(FGs2SeasonRatingConfigToEzConfig(v));
            }
            return r;
        }()
    );
    Future->GetTask().OnSuccessDelegate().BindLambda([&](auto Result)
    {
        FGs2CoreOwnTransaction ReturnTransaction;
        const FGs2Error ReturnError;
        OnError.Broadcast(ReturnTransaction, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](auto Error)
    {
        FGs2CoreOwnTransaction ReturnTransaction;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnTransaction, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}