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

#include "GlobalCounter/Model/Gs2GlobalCounterUser.h"
#include "GlobalCounter/Domain/EzGs2GlobalCounter.h"
#include "GlobalCounter/Model/Gs2GlobalCounterContribution.h"
#include "GlobalCounter/Model/Gs2GlobalCounterReceivedReward.h"
#include "Core/Model/Gs2AccessToken.h"
#include "GlobalCounter/Model/Gs2GlobalCounterContribution.h"
#include "GlobalCounter/Model/Gs2GlobalCounterReceivedReward.h"
#include "Core/BpGs2Constant.h"

FGs2GlobalCounterOwnContribution UGs2GlobalCounterUserFunctionLibrary::OwnContribution(
    FGs2GlobalCounterOwnUser User,
    FString CounterName,
    FString TargetId,
    int64 Season
)
{
    FGs2GlobalCounterOwnContribution Return;
    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterUserFunctionLibrary::OwnContribution] User parameter specification is missing."))
        return Return;
    }
    if (CounterName == "") {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterUserFunctionLibrary::OwnContribution] CounterName parameter specification is missing."))
        return Return;
    }
    if (TargetId == "") {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterUserFunctionLibrary::OwnContribution] TargetId parameter specification is missing."))
        return Return;
    }
    Return.Value = User.Value->Contribution(
        CounterName,
        TargetId,
        Season
    );
    return Return;
}

FGs2GlobalCounterOwnReceivedReward UGs2GlobalCounterUserFunctionLibrary::OwnReceivedReward(
    FGs2GlobalCounterOwnUser User,
    FString CounterName,
    FString TargetId,
    int64 Season
)
{
    FGs2GlobalCounterOwnReceivedReward Return;
    if (User.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterUserFunctionLibrary::OwnReceivedReward] User parameter specification is missing."))
        return Return;
    }
    if (CounterName == "") {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterUserFunctionLibrary::OwnReceivedReward] CounterName parameter specification is missing."))
        return Return;
    }
    if (TargetId == "") {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterUserFunctionLibrary::OwnReceivedReward] TargetId parameter specification is missing."))
        return Return;
    }
    Return.Value = User.Value->ReceivedReward(
        CounterName,
        TargetId,
        Season
    );
    return Return;
}