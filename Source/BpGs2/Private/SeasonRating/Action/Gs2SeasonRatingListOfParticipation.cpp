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

#include "SeasonRating/Action/Gs2SeasonRatingListOfParticipation.h"
#include "SeasonRating/Model/Gs2SeasonRatingParticipation.h"
#include "Core/BpGs2Constant.h"

UGs2SeasonRatingListOfParticipationAsyncFunction::UGs2SeasonRatingListOfParticipationAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2SeasonRatingListOfParticipationAsyncFunction* UGs2SeasonRatingListOfParticipationAsyncFunction::ListOfParticipation(
    UObject* WorldContextObject,
    FGs2SeasonRatingOwnUser User
)
{
    UGs2SeasonRatingListOfParticipationAsyncFunction* Action = NewObject<UGs2SeasonRatingListOfParticipationAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2SeasonRatingListOfParticipationAsyncFunction::ListOfParticipation] User parameter specification is missing."))
        return Action;
    }
    Action->User = User;
    return Action;
}

void UGs2SeasonRatingListOfParticipationAsyncFunction::Activate()
{
    TArray<FGs2SeasonRatingParticipationValue> ReturnParticipations;
    FGs2Error ReturnError;

    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2SeasonRatingListOfParticipationAsyncFunction::Activate] User parameter specification is missing."))
        return;
    }
    const auto It = User.Value->Participations(
    );
    for (auto v : *It)
    {
        ReturnParticipations.Add(EzParticipationToFGs2SeasonRatingParticipationValue(v->Current()));
    }
    OnSuccess.Broadcast(ReturnParticipations, ReturnError);
}