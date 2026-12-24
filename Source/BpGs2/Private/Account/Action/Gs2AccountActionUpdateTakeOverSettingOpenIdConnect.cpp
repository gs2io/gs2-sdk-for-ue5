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
 *
 * deny overwrite
 */

#include "Account/Action/Gs2AccountActionUpdateTakeOverSettingOpenIdConnect.h"
#include "Core/BpGs2Constant.h"

UGs2AccountUpdateTakeOverSettingOpenIdConnectAsyncFunction::UGs2AccountUpdateTakeOverSettingOpenIdConnectAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2AccountUpdateTakeOverSettingOpenIdConnectAsyncFunction* UGs2AccountUpdateTakeOverSettingOpenIdConnectAsyncFunction::UpdateTakeOverSettingOpenIdConnect(
    UObject* WorldContextObject,
    FGs2AccountOwnAccount Account,
    int32 Type,
    FString IdToken,
    FString AuthorizationCode
)
{
    UGs2AccountUpdateTakeOverSettingOpenIdConnectAsyncFunction* Action = NewObject<UGs2AccountUpdateTakeOverSettingOpenIdConnectAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (Account.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2AccountUpdateTakeOverSettingOpenIdConnectAsyncFunction::UpdateTakeOverSettingOpenIdConnect] Account parameter specification is missing."))
        return Action;
    }
    Action->Account = Account;
    Action->Type = Type;
    Action->IdToken = IdToken;
    Action->AuthorizationCode = AuthorizationCode;
    return Action;
}

void UGs2AccountUpdateTakeOverSettingOpenIdConnectAsyncFunction::Activate()
{
    if (Account.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2AccountUpdateTakeOverSettingOpenIdConnectAsyncFunction] Account parameter specification is missing."))
        return;
    }

    auto Future = Account.Value->UpdateTakeOverSettingOpenIdConnect(
        Type,
        IdToken,
        AuthorizationCode
    );
    Future->GetTask().OnSuccessDelegate().BindLambda([&](auto Result)
    {
        FGs2AccountOwnTakeOver ReturnTakeOver;
        ReturnTakeOver.Value = Result;
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnTakeOver, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](auto Error)
    {
        FGs2AccountOwnTakeOver ReturnTakeOver;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnTakeOver, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}