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

#include "Chat/Action/Gs2ChatListOfPostBan.h"
#include "Chat/Model/Gs2ChatPostBan.h"
#include "Core/BpGs2Constant.h"

UGs2ChatListOfPostBanAsyncFunction::UGs2ChatListOfPostBanAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2ChatListOfPostBanAsyncFunction* UGs2ChatListOfPostBanAsyncFunction::ListOfPostBan(
    UObject* WorldContextObject,
    FGs2ChatOwnUser User
)
{
    UGs2ChatListOfPostBanAsyncFunction* Action = NewObject<UGs2ChatListOfPostBanAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2ChatListOfPostBanAsyncFunction::ListOfPostBan] User parameter specification is missing."))
        return Action;
    }
    Action->User = User;
    return Action;
}

void UGs2ChatListOfPostBanAsyncFunction::Activate()
{
    TArray<FGs2ChatPostBanValue> ReturnPostBans;
    FGs2Error ReturnError;

    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2ChatListOfPostBanAsyncFunction::Activate] User parameter specification is missing."))
        return;
    }
    const auto It = User.Value->PostBans(
    );
    for (auto v : *It)
    {
        ReturnPostBans.Add(EzPostBanToFGs2ChatPostBanValue(v->Current()));
    }
    OnSuccess.Broadcast(ReturnPostBans, ReturnError);
}