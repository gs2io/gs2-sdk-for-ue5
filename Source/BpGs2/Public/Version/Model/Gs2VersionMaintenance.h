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

#include "Version/Model/Gs2VersionEzMaintenance.h"
#include "Gs2VersionMaintenance.generated.h"

USTRUCT(BlueprintType)
struct FGs2VersionMaintenance
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString Name = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString Metadata = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    bool StopsAllApis = false;
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    int64 EndAt = 0;
};

inline FGs2VersionMaintenance EzMaintenanceToFGs2VersionMaintenance(
    const Gs2::UE5::Version::Model::FEzMaintenancePtr Model
)
{
    FGs2VersionMaintenance Value;
    Value.Name = Model->GetName() ? *Model->GetName() : "";
    Value.Metadata = Model->GetMetadata() ? *Model->GetMetadata() : "";
    Value.StopsAllApis = Model->GetStopsAllApis() ? *Model->GetStopsAllApis() : false;
    Value.EndAt = Model->GetEndAt() ? *Model->GetEndAt() : 0;
    return Value;
}

inline Gs2::UE5::Version::Model::FEzMaintenancePtr FGs2VersionMaintenanceToEzMaintenance(
    const FGs2VersionMaintenance Model
)
{
    return MakeShared<Gs2::UE5::Version::Model::FEzMaintenance>()
        ->WithName(Model.Name)
        ->WithMetadata(Model.Metadata)
        ->WithStopsAllApis(Model.StopsAllApis)
        ->WithEndAt(Model.EndAt);
}