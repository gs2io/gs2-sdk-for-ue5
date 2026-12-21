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

#pragma once

#include "CoreMinimal.h"
#include "GlobalCounter/Model/Gs2GlobalCounterCounter.h"
#include "GlobalCounter/Model/Gs2GlobalCounterNamespace.h"
#include "../../Core/Model/Gs2Error.h"
#include "Core/Model/Gs2CoreTransaction.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2GlobalCounterActionGetCounters.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterGetCountersSuccessDelegate, const TArray<FGs2GlobalCounterCounter>&, Counters, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterGetCountersErrorDelegate, const TArray<FGs2GlobalCounterCounter>&, Counters, const FGs2Error, Error);

UCLASS()
class BPGS2_API UGs2GlobalCounterGetCountersAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2GlobalCounterNamespace Namespace;
    FString CounterName; /* diff +++ */
    TArray<FString> TargetIds;

public:

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterGetCountersSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterGetCountersErrorDelegate OnError;

    UGs2GlobalCounterGetCountersAsyncFunction(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, DisplayName="Gs2::GlobalCounter::Counter::Action::GetCounters", Category="Game Server Services|GS2-GlobalCounter|Namespace|Counter|Action", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2GlobalCounterGetCountersAsyncFunction* GetCounters(
        UObject* WorldContextObject,
        FGs2GlobalCounterNamespace Namespace,
        FString CounterName, /* diff +++ */
        TArray<FString> TargetIds
    );

    virtual void Activate() override;
};