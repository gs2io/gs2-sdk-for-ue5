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

#include "Version/Model/Gs2VersionEzMaintenance.h"

namespace Gs2::UE5::Version::Model
{

    TSharedPtr<FEzMaintenance> FEzMaintenance::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FEzMaintenance> FEzMaintenance::WithMetadata(
        const TOptional<FString> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<FEzMaintenance> FEzMaintenance::WithStopsAllApis(
        const TOptional<bool> StopsAllApis
    )
    {
        this->StopsAllApisValue = StopsAllApis;
        return SharedThis(this);
    }

    TSharedPtr<FEzMaintenance> FEzMaintenance::WithEndAt(
        const TOptional<int64> EndAt
    )
    {
        this->EndAtValue = EndAt;
        return SharedThis(this);
    }
    TOptional<FString> FEzMaintenance::GetName() const
    {
        return NameValue;
    }
    TOptional<FString> FEzMaintenance::GetMetadata() const
    {
        return MetadataValue;
    }
    TOptional<bool> FEzMaintenance::GetStopsAllApis() const
    {
        return StopsAllApisValue;
    }

    FString FEzMaintenance::GetStopsAllApisString() const
    {
        if (!StopsAllApisValue.IsSet())
        {
            return FString("null");
        }
        return FString(StopsAllApisValue.GetValue() ? "true" : "false");
    }
    TOptional<int64> FEzMaintenance::GetEndAt() const
    {
        return EndAtValue;
    }

    FString FEzMaintenance::GetEndAtString() const
    {
        if (!EndAtValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), EndAtValue.GetValue());
    }

    Gs2::Version::Model::FMaintenancePtr FEzMaintenance::ToModel() const
    {
        return MakeShared<Gs2::Version::Model::FMaintenance>()
            ->WithName(NameValue)
            ->WithMetadata(MetadataValue)
            ->WithStopsAllApis(StopsAllApisValue)
            ->WithEndAt(EndAtValue);
    }

    TSharedPtr<FEzMaintenance> FEzMaintenance::FromModel(const Gs2::Version::Model::FMaintenancePtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzMaintenance>()
            ->WithName(Model->GetName())
            ->WithMetadata(Model->GetMetadata())
            ->WithStopsAllApis(Model->GetStopsAllApis())
            ->WithEndAt(Model->GetEndAt());
    }
}