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
#include "GlobalCounter/Model/Gs2GlobalCounterUser.h"
#include "../../Core/Model/Gs2Error.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "Gs2GlobalCounterListOfContribution.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterListOfContributionSuccessDelegate, const TArray<FGs2GlobalCounterContributionValue>&, Values, const FGs2Error, Error);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGs2GlobalCounterListOfContributionErrorDelegate, const TArray<FGs2GlobalCounterContributionValue>&, Values, const FGs2Error, Error);

UCLASS()
class BPGS2_API UGs2GlobalCounterListOfContributionAsyncFunction : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()

    FGs2GlobalCounterOwnUser User;

public:
    FString CounterName;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterListOfContributionSuccessDelegate OnSuccess;

    UPROPERTY(Category = Gs2, BlueprintAssignable)
    FGs2GlobalCounterListOfContributionErrorDelegate OnError;

    UGs2GlobalCounterListOfContributionAsyncFunction(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, DisplayName="Gs2::GlobalCounter::Fetch::ListOfContribution", Category="Game Server Services|GS2-GlobalCounter|Namespace|User|Contribution|Fetch", meta=(WorldContext="WorldContextObject", BlueprintInternalUseOnly="true"))
    static UGs2GlobalCounterListOfContributionAsyncFunction* ListOfContribution(
        UObject* WorldContextObject,
        FGs2GlobalCounterOwnUser User,
        FString CounterName
    );

    virtual void Activate() override;
};