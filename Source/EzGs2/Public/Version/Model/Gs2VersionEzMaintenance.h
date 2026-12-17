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
#include "Version/Model/Maintenance.h"

namespace Gs2::UE5::Version::Model
{
	class EZGS2_API FEzMaintenance final : public TSharedFromThis<FEzMaintenance>
	{
        TOptional<FString> NameValue;
        TOptional<FString> MetadataValue;
        TOptional<bool> StopsAllApisValue;
        TOptional<int64> EndAtValue;

	public:
        TSharedPtr<FEzMaintenance> WithName(const TOptional<FString> Name);
        TSharedPtr<FEzMaintenance> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FEzMaintenance> WithStopsAllApis(const TOptional<bool> StopsAllApis);
        TSharedPtr<FEzMaintenance> WithEndAt(const TOptional<int64> EndAt);

        TOptional<FString> GetName() const;

        TOptional<FString> GetMetadata() const;

        TOptional<bool> GetStopsAllApis() const;
        FString GetStopsAllApisString() const;

        TOptional<int64> GetEndAt() const;
        FString GetEndAtString() const;

        Gs2::Version::Model::FMaintenancePtr ToModel() const;
        static TSharedPtr<FEzMaintenance> FromModel(Gs2::Version::Model::FMaintenancePtr Model);
    };
    typedef TSharedPtr<FEzMaintenance> FEzMaintenancePtr;
}