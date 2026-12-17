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
#include "Core/Gs2Object.h"

namespace Gs2::Version::Model
{
    class GS2VERSION_API FMaintenance final : public FGs2Object, public TSharedFromThis<FMaintenance>
    {
        TOptional<FString> NameValue;
        TOptional<FString> MetadataValue;
        TOptional<bool> StopsAllApisValue;
        TOptional<int64> EndAtValue;

    public:
        FMaintenance();
        FMaintenance(
            const FMaintenance& From
        );
        virtual ~FMaintenance() override = default;

        TSharedPtr<FMaintenance> WithName(const TOptional<FString> Name);
        TSharedPtr<FMaintenance> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FMaintenance> WithStopsAllApis(const TOptional<bool> StopsAllApis);
        TSharedPtr<FMaintenance> WithEndAt(const TOptional<int64> EndAt);

        TOptional<FString> GetName() const;
        TOptional<FString> GetMetadata() const;
        TOptional<bool> GetStopsAllApis() const;
        FString GetStopsAllApisString() const;
        TOptional<int64> GetEndAt() const;
        FString GetEndAtString() const;


        static TSharedPtr<FMaintenance> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FMaintenance, ESPMode::ThreadSafe> FMaintenancePtr;
}