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
#include "Experience/Domain/Model/Gs2ExperienceEzLevelSyncGameSessionDomain.h"
#include "Core/BpGs2Constant.h"
#include "Gs2ExperienceLevelSync.generated.h"

USTRUCT(BlueprintType)
struct FGs2ExperienceOwnLevelSync
{
    GENERATED_BODY()

    Gs2::UE5::Experience::Domain::Model::FEzLevelSyncGameSessionDomainPtr Value = nullptr;
};

USTRUCT(BlueprintType)
struct FGs2ExperienceLevelSyncValue
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    FString ExperienceName = "";
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    TArray<FString> PropertyIds = TArray<FString>();
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int32 Capacity = 0;
    UPROPERTY(Category = Gs2, BlueprintReadOnly)
    int64 SyncRankValue = 0;
};

inline FGs2ExperienceLevelSyncValue EzLevelSyncToFGs2ExperienceLevelSyncValue(
    const Gs2::UE5::Experience::Model::FEzLevelSyncPtr Model
)
{
    FGs2ExperienceLevelSyncValue Value;
    if (Model == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2ExperienceLevelSyncFunctionLibrary::EzLevelSyncToFGs2ExperienceLevelSyncValue] Model parameter specification is missing."))
        return Value;
    }
    Value.ExperienceName = Model->GetExperienceName() ? *Model->GetExperienceName() : "";
    Value.PropertyIds = Model->GetPropertyIds() ? [&]
    {
        TArray<FString> r;
        for (auto v : *Model->GetPropertyIds())
        {
            r.Add(v);
        }
        return r;
    }() : TArray<FString>();
    Value.Capacity = Model->GetCapacity() ? *Model->GetCapacity() : 0;
    Value.SyncRankValue = Model->GetSyncRankValue() ? *Model->GetSyncRankValue() : 0;
    return Value;
}

inline Gs2::UE5::Experience::Model::FEzLevelSyncPtr FGs2ExperienceLevelSyncValueToEzLevelSync(
    const FGs2ExperienceLevelSyncValue Model
)
{
    return MakeShared<Gs2::UE5::Experience::Model::FEzLevelSync>()
        ->WithExperienceName(Model.ExperienceName)
        ->WithPropertyIds([&]{
            auto r = MakeShared<TArray<FString>>();
            for (auto v : Model.PropertyIds) {
                r->Add(v);
            }
            return r;
        }())
        ->WithCapacity(Model.Capacity)
        ->WithSyncRankValue(Model.SyncRankValue);
}

UCLASS()
class BPGS2_API UGs2ExperienceLevelSyncFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
};