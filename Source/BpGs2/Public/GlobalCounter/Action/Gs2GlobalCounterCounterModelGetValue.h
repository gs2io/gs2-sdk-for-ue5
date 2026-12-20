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
#include "GlobalCounter/Model/Gs2GlobalCounterCounterModel.h"
#include "GlobalCounter/Model/Gs2GlobalCounterCounterModel.h"
#include "../../Core/Model/Gs2Error.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2GlobalCounterCounterModelGetValue.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterCounterModelGetValueSuccessDelegate, FGs2GlobalCounterCounterModelValue, Value, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterCounterModelGetValueErrorDelegate, FGs2GlobalCounterCounterModelValue, Value, const FGs2Error, Error);

UCLASS()
class BPGS2_API UGs2GlobalCounterCounterModelGetValueAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2GlobalCounterCounterModel CounterModel;

public:

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterCounterModelGetValueSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterCounterModelGetValueErrorDelegate OnError;

    UGs2GlobalCounterCounterModelGetValueAsyncFunction(const FObjectInitializer& ObjectInitializer);

    UFUNCTION(BlueprintCallable, DisplayName="Gs2::GlobalCounter::Fetch::GetValueOfCounterModel", Category="Game Server Services|GS2-GlobalCounter|Namespace|CounterModel|Fetch", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2GlobalCounterCounterModelGetValueAsyncFunction* CounterModelGetValue(
        UObject* WorldContextObject,
        FGs2GlobalCounterCounterModel CounterModel
    );

    virtual void Activate() override;
};