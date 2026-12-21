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
#include "SeasonRating/Model/Gs2SeasonRatingSeasonModel.h"
#include "SeasonRating/Model/Gs2SeasonRatingConfig.h"
#include "SeasonRating/Model/Gs2SeasonRatingReceivedSeasonReward.h"
#include "../../Core/Model/Gs2Error.h"
#include "Core/Model/Gs2CoreTransaction.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2SeasonRatingActionReceiveSeasonReward.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2SeasonRatingReceiveSeasonRewardSuccessDelegate, FGs2CoreOwnTransaction, Transaction, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2SeasonRatingReceiveSeasonRewardErrorDelegate, FGs2CoreOwnTransaction, Transaction, const FGs2Error, Error);


UCLASS()
class BPGS2_API UGs2SeasonRatingReceiveSeasonRewardAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2SeasonRatingOwnReceivedSeasonReward ReceivedSeasonReward;
    TArray<FGs2SeasonRatingConfig> Config;

public:

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2SeasonRatingReceiveSeasonRewardSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2SeasonRatingReceiveSeasonRewardErrorDelegate OnError;

    UGs2SeasonRatingReceiveSeasonRewardAsyncFunction(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, DisplayName="Gs2::SeasonRating::ReceivedSeasonReward::Action::ReceiveSeasonReward", Category="Game Server Services|GS2-SeasonRating|Namespace|User|ReceivedSeasonReward|Action", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2SeasonRatingReceiveSeasonRewardAsyncFunction* ReceiveSeasonReward(
        UObject* WorldContextObject,
        FGs2SeasonRatingOwnReceivedSeasonReward ReceivedSeasonReward,
        TArray<FGs2SeasonRatingConfig> Config
    );

    virtual void Activate() override;
};