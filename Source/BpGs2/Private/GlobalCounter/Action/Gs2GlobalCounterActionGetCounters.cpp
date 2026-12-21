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
 * deny overwrite
 */

#include "GlobalCounter/Action/Gs2GlobalCounterActionGetCounters.h"
#include "Core/BpGs2Constant.h"

UGs2GlobalCounterGetCountersAsyncFunction::UGs2GlobalCounterGetCountersAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2GlobalCounterGetCountersAsyncFunction* UGs2GlobalCounterGetCountersAsyncFunction::GetCounters(
    UObject* WorldContextObject,
    FGs2GlobalCounterNamespace Namespace,
    FString CounterName, /* diff +++ */
    TArray<FString> TargetIds
)
{
    UGs2GlobalCounterGetCountersAsyncFunction* Action = NewObject<UGs2GlobalCounterGetCountersAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (Namespace.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterGetCountersAsyncFunction::GetCounters] Namespace parameter specification is missing."))
        return Action;
    }
    Action->Namespace = Namespace;
    Action->CounterName = CounterName; /* diff +++ */
    Action->TargetIds = TargetIds;
    return Action;
}

void UGs2GlobalCounterGetCountersAsyncFunction::Activate()
{
    if (Namespace.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterGetCountersAsyncFunction] Namespace parameter specification is missing."))
        return;
    }

    auto Future = Namespace.Value->GetCounters(
        CounterName, /* diff +++ */
        TargetIds
    );
    Future->GetTask().OnSuccessDelegate().BindLambda([&](auto Result)
    {
        TArray<FGs2GlobalCounterCounter> ReturnCounter;
        for (int i=0; i<Result->Num(); i++)
        {
            FGs2GlobalCounterCounter r;
            r.Value = (*Result)[i];
            ReturnCounter.Add(r);
        }
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnCounter, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](auto Error)
    {
        TArray<FGs2GlobalCounterCounter> ReturnCounter;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnSuccess.Broadcast(ReturnCounter, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}