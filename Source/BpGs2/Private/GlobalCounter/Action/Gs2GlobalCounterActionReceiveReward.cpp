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

#include "GlobalCounter/Action/Gs2GlobalCounterActionReceiveReward.h"
#include "Core/BpGs2Constant.h"

UGs2GlobalCounterReceiveRewardAsyncFunction::UGs2GlobalCounterReceiveRewardAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2GlobalCounterReceiveRewardAsyncFunction* UGs2GlobalCounterReceiveRewardAsyncFunction::ReceiveReward(
    UObject* WorldContextObject,
    FGs2GlobalCounterOwnUser User,
    FString CounterName, /* diff +++ */
    int64 Threshold,
    FString TargetId, /* diff +++ */
    TArray<FGs2GlobalCounterConfig> Config
)
{
    UGs2GlobalCounterReceiveRewardAsyncFunction* Action = NewObject<UGs2GlobalCounterReceiveRewardAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterReceiveRewardAsyncFunction::ReceiveReward] User parameter specification is missing."))
        return Action;
    }
    Action->User = User;
    Action->CounterName = CounterName; /* diff +++ */
    Action->Threshold = Threshold;
    Action->TargetId = TargetId; /* diff +++ */
    Action->Config = Config;
    return Action;
}

void UGs2GlobalCounterReceiveRewardAsyncFunction::Activate()
{
    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterReceiveRewardAsyncFunction] User parameter specification is missing."))
        return;
    }

    auto Future = User.Value->ReceiveReward(
        CounterName, /* diff +++ */
        Threshold,
        TargetId.IsEmpty() ? TOptional<FString>() : TOptional<FString>(TargetId), /* diff +++ */
        [&]
        {
            TArray<Gs2::UE5::GlobalCounter::Model::FEzConfigPtr> r;
            for (auto v : Config)
            {
                r.Add(FGs2GlobalCounterConfigToEzConfig(v));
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