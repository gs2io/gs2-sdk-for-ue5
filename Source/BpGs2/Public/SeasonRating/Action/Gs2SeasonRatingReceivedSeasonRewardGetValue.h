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
#include "SeasonRating/Model/Gs2SeasonRatingReceivedSeasonReward.h"
#include "SeasonRating/Model/Gs2SeasonRatingReceivedSeasonReward.h"
#include "../../Core/Model/Gs2Error.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2SeasonRatingReceivedSeasonRewardGetValue.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2SeasonRatingReceivedSeasonRewardGetValueSuccessDelegate, FGs2SeasonRatingReceivedSeasonRewardValue, Value, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2SeasonRatingReceivedSeasonRewardGetValueErrorDelegate, FGs2SeasonRatingReceivedSeasonRewardValue, Value, const FGs2Error, Error);

UCLASS()
class BPGS2_API UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2SeasonRatingOwnReceivedSeasonReward ReceivedSeasonReward;

public:

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2SeasonRatingReceivedSeasonRewardGetValueSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2SeasonRatingReceivedSeasonRewardGetValueErrorDelegate OnError;

    UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction(const FObjectInitializer& ObjectInitializer);

    UFUNCTION(BlueprintCallable, DisplayName="Gs2::SeasonRating::Fetch::GetValueOfReceivedSeasonReward", Category="Game Server Services|GS2-SeasonRating|Namespace|User|ReceivedSeasonReward|Fetch", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2SeasonRatingReceivedSeasonRewardGetValueAsyncFunction* ReceivedSeasonRewardGetValue(
        UObject* WorldContextObject,
        FGs2SeasonRatingOwnReceivedSeasonReward ReceivedSeasonReward
    );

    virtual void Activate() override;
};