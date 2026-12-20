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

#pragma once

#include "CoreMinimal.h"
#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzNamespaceDomain.h"
#include "Core/BpGs2Constant.h"
#include "Gs2GlobalCounterNamespace.generated.h"

USTRUCT(BlueprintType)
struct FGs2GlobalCounterNamespace
{
    GENERATED_BODY()

    Gs2::UE5::GlobalCounter::Domain::Model::FEzNamespaceDomainPtr Value = nullptr;
};

UCLASS()
class BPGS2_API UGs2GlobalCounterNamespaceFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

    UFUNCTION(BlueprintCallable, DisplayName="Gs2::GlobalCounter::CounterModel", Category="Game Server Services|GS2-GlobalCounter|Namespace|CounterModel", meta=(WorldContext="WorldContextObject"))
    static UPARAM(DisplayName="CounterModel") FGs2GlobalCounterCounterModel CounterModel(
        FGs2GlobalCounterNamespace Namespace,
        FString CounterName
    );

    UFUNCTION(BlueprintCallable, DisplayName="Gs2::GlobalCounter::Counter", Category="Game Server Services|GS2-GlobalCounter|Namespace|Counter", meta=(WorldContext="WorldContextObject"))
    static UPARAM(DisplayName="Counter") FGs2GlobalCounterCounter Counter(
        FGs2GlobalCounterNamespace Namespace,
        FString CounterName,
        FString TargetId,
        int64 Season
    );
    UFUNCTION(BlueprintCallable, DisplayName="Gs2::GlobalCounter::Me", Category="Game Server Services|GS2-GlobalCounter|Namespace|User", meta=(WorldContext="WorldContextObject"))
    static UPARAM(DisplayName="User") FGs2GlobalCounterOwnUser Me(
        FGs2GlobalCounterNamespace Namespace,
        FGs2AccessToken AccessToken
    );
};