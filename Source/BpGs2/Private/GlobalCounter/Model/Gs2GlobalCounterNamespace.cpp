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

#include "GlobalCounter/Model/Gs2GlobalCounterNamespace.h"
#include "GlobalCounter/Domain/EzGs2GlobalCounter.h"
#include "GlobalCounter/Model/Gs2GlobalCounterCounterModel.h"
#include "GlobalCounter/Model/Gs2GlobalCounterCounter.h"
#include "Core/Model/Gs2AccessToken.h"
#include "GlobalCounter/Model/Gs2GlobalCounterCounterModel.h"
#include "GlobalCounter/Model/Gs2GlobalCounterCounter.h"
#include "GlobalCounter/Model/Gs2GlobalCounterUser.h"
#include "Core/BpGs2Constant.h"

FGs2GlobalCounterCounterModel UGs2GlobalCounterNamespaceFunctionLibrary::CounterModel(
    FGs2GlobalCounterNamespace Namespace,
    FString CounterName
)
{
    FGs2GlobalCounterCounterModel Return;
    if (Namespace.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterNamespaceFunctionLibrary::CounterModel] Namespace parameter specification is missing."))
        return Return;
    }
    if (CounterName == "") {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterNamespaceFunctionLibrary::CounterModel] CounterName parameter specification is missing."))
        return Return;
    }
    Return.Value = Namespace.Value->CounterModel(
        CounterName
    );
    return Return;
}

FGs2GlobalCounterCounter UGs2GlobalCounterNamespaceFunctionLibrary::Counter(
    FGs2GlobalCounterNamespace Namespace,
    FString CounterName,
    FString TargetId,
    int64 Season
)
{
    FGs2GlobalCounterCounter Return;
    if (Namespace.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterNamespaceFunctionLibrary::Counter] Namespace parameter specification is missing."))
        return Return;
    }
    if (CounterName == "") {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterNamespaceFunctionLibrary::Counter] CounterName parameter specification is missing."))
        return Return;
    }
    if (TargetId == "") {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterNamespaceFunctionLibrary::Counter] TargetId parameter specification is missing."))
        return Return;
    }
    Return.Value = Namespace.Value->Counter(
        CounterName,
        TargetId,
        Season
    );
    return Return;
}

FGs2GlobalCounterOwnUser UGs2GlobalCounterNamespaceFunctionLibrary::Me(
    FGs2GlobalCounterNamespace Namespace,
    FGs2AccessToken AccessToken
)
{
    FGs2GlobalCounterOwnUser Return;
    if (Namespace.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterNamespaceFunctionLibrary::Me] Namespace parameter specification is missing."))
        return Return;
    }
    if (AccessToken.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2GlobalCounterNamespaceFunctionLibrary::Me] AccessToken parameter specification is missing."))
        return Return;
    }
    Return.Value = Namespace.Value->Me(AccessToken.Value);
    return Return;
}