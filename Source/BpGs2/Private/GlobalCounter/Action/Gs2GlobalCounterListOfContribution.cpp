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

#include "GlobalCounter/Action/Gs2GlobalCounterListOfContribution.h"
#include "GlobalCounter/Model/Gs2GlobalCounterContribution.h"
#include "Core/BpGs2Constant.h"

UGs2GlobalCounterListOfContributionAsyncFunction::UGs2GlobalCounterListOfContributionAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2GlobalCounterListOfContributionAsyncFunction* UGs2GlobalCounterListOfContributionAsyncFunction::ListOfContribution(
    UObject* WorldContextObject,
    FGs2GlobalCounterOwnUser User,
    FString CounterName
)
{
    UGs2GlobalCounterListOfContributionAsyncFunction* Action = NewObject<UGs2GlobalCounterListOfContributionAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterListOfContributionAsyncFunction::ListOfContribution] User parameter specification is missing."))
        return Action;
    }
    Action->User = User;
    Action->CounterName = CounterName;
    return Action;
}

void UGs2GlobalCounterListOfContributionAsyncFunction::Activate()
{
    TArray<FGs2GlobalCounterContributionValue> ReturnContributions;
    FGs2Error ReturnError;

    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterListOfContributionAsyncFunction::Activate] User parameter specification is missing."))
        return;
    }
    const auto It = User.Value->Contributions(
        CounterName
    );
    for (auto v : *It)
    {
        ReturnContributions.Add(EzContributionToFGs2GlobalCounterContributionValue(v->Current()));
    }
    OnSuccess.Broadcast(ReturnContributions, ReturnError);
}