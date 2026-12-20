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

#include "GlobalCounter/Action/Gs2GlobalCounterContributionGetValue.h"
#include "Core/BpGs2Constant.h"

UGs2GlobalCounterContributionGetValueAsyncFunction::UGs2GlobalCounterContributionGetValueAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2GlobalCounterContributionGetValueAsyncFunction* UGs2GlobalCounterContributionGetValueAsyncFunction::ContributionGetValue(
    UObject* WorldContextObject,
    FGs2GlobalCounterOwnContribution Contribution
)
{
    UGs2GlobalCounterContributionGetValueAsyncFunction* Action = NewObject<UGs2GlobalCounterContributionGetValueAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (Contribution.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterContributionGetValueAsyncFunction::ContributionGetValue] Contribution parameter specification is missing."))
        return Action;
    }
    Action->Contribution = Contribution;
    return Action;
}

void UGs2GlobalCounterContributionGetValueAsyncFunction::Activate()
{
    auto Future = Contribution.Value->Model();
    Future->GetTask().OnSuccessDelegate().BindLambda([&](const auto Result)
    {
        auto ReturnValue = EzContributionToFGs2GlobalCounterContributionValue(Result);
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnValue, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](const auto Error)
    {
        FGs2GlobalCounterContributionValue ReturnContribution;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnContribution, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}