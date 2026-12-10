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

#include "Chat/Action/Gs2ChatActionSubscribe.h"
#include "Core/BpGs2Constant.h"

UGs2ChatSubscribeAsyncFunction::UGs2ChatSubscribeAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2ChatSubscribeAsyncFunction* UGs2ChatSubscribeAsyncFunction::Subscribe(
    UObject* WorldContextObject,
    FGs2ChatOwnSubscribe SubscribeValue,
    TArray<FGs2ChatNotificationType> NotificationTypes,
    FString Password,
    FGs2ChatTimeSpan Ttl
)
{
    UGs2ChatSubscribeAsyncFunction* Action = NewObject<UGs2ChatSubscribeAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (SubscribeValue.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2ChatSubscribeAsyncFunction::Subscribe] Subscribe parameter specification is missing."))
        return Action;
    }
    Action->SubscribeValue = SubscribeValue;
    Action->NotificationTypes = NotificationTypes;
    Action->Password = Password;
    Action->Ttl = Ttl;
    return Action;
}

void UGs2ChatSubscribeAsyncFunction::Activate()
{
    if (SubscribeValue.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2ChatSubscribeAsyncFunction] Subscribe parameter specification is missing."))
        return;
    }

    auto Future = SubscribeValue.Value->Subscribe(
        [&]
        {
            TArray<Gs2::UE5::Chat::Model::FEzNotificationTypePtr> r;
            for (auto v : NotificationTypes)
            {
                r.Add(FGs2ChatNotificationTypeToEzNotificationType(v));
            }
            return r;
        }(),
        Password,
        FGs2ChatTimeSpanToEzTimeSpan(Ttl)
    );
    Future->GetTask().OnSuccessDelegate().BindLambda([&](auto Result)
    {
        FGs2ChatOwnSubscribe ReturnSubscribe;
        ReturnSubscribe.Value = Result;
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnSubscribe, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](auto Error)
    {
        FGs2ChatOwnSubscribe ReturnSubscribe;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnSubscribe, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}