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

#include "GlobalCounter/Action/Gs2GlobalCounterCounterModelGetValue.h"
#include "Core/BpGs2Constant.h"

UGs2GlobalCounterCounterModelGetValueAsyncFunction::UGs2GlobalCounterCounterModelGetValueAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2GlobalCounterCounterModelGetValueAsyncFunction* UGs2GlobalCounterCounterModelGetValueAsyncFunction::CounterModelGetValue(
    UObject* WorldContextObject,
    FGs2GlobalCounterCounterModel CounterModel
)
{
    UGs2GlobalCounterCounterModelGetValueAsyncFunction* Action = NewObject<UGs2GlobalCounterCounterModelGetValueAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (CounterModel.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterCounterModelGetValueAsyncFunction::CounterModelGetValue] CounterModel parameter specification is missing."))
        return Action;
    }
    Action->CounterModel = CounterModel;
    return Action;
}

void UGs2GlobalCounterCounterModelGetValueAsyncFunction::Activate()
{
    auto Future = CounterModel.Value->Model();
    Future->GetTask().OnSuccessDelegate().BindLambda([&](const auto Result)
    {
        auto ReturnValue = EzCounterModelToFGs2GlobalCounterCounterModelValue(Result);
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnValue, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](const auto Error)
    {
        FGs2GlobalCounterCounterModelValue ReturnCounterModel;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnCounterModel, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}