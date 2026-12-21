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
#include "SeasonRating/Model/Gs2SeasonRatingParticipation.h"
#include "SeasonRating/Model/Gs2SeasonRatingParticipation.h"
#include "../../Core/Model/Gs2Error.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2SeasonRatingParticipationGetValue.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2SeasonRatingParticipationGetValueSuccessDelegate, FGs2SeasonRatingParticipationValue, Value, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2SeasonRatingParticipationGetValueErrorDelegate, FGs2SeasonRatingParticipationValue, Value, const FGs2Error, Error);

UCLASS()
class BPGS2_API UGs2SeasonRatingParticipationGetValueAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2SeasonRatingOwnParticipation Participation;

public:

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2SeasonRatingParticipationGetValueSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2SeasonRatingParticipationGetValueErrorDelegate OnError;

    UGs2SeasonRatingParticipationGetValueAsyncFunction(const FObjectInitializer& ObjectInitializer);

    UFUNCTION(BlueprintCallable, DisplayName="Gs2::SeasonRating::Fetch::GetValueOfParticipation", Category="Game Server Services|GS2-SeasonRating|Namespace|User|Participation|Fetch", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2SeasonRatingParticipationGetValueAsyncFunction* ParticipationGetValue(
        UObject* WorldContextObject,
        FGs2SeasonRatingOwnParticipation Participation
    );

    virtual void Activate() override;
};