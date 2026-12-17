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
#include "Core/Model/ResultMetadata.h"
#include "../Model/MaintenanceModelMaster.h"

namespace Gs2::Version::Result
{
    class GS2VERSION_API FDescribeMaintenanceModelMastersResult final : public TSharedFromThis<FDescribeMaintenanceModelMastersResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FMaintenanceModelMaster>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeMaintenanceModelMastersResult();
        FDescribeMaintenanceModelMastersResult(
            const FDescribeMaintenanceModelMastersResult& From
        );
        ~FDescribeMaintenanceModelMastersResult() = default;

        TSharedPtr<FDescribeMaintenanceModelMastersResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FMaintenanceModelMaster>>> Items);
        TSharedPtr<FDescribeMaintenanceModelMastersResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeMaintenanceModelMastersResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FMaintenanceModelMaster>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeMaintenanceModelMastersResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeMaintenanceModelMastersResult, ESPMode::ThreadSafe> FDescribeMaintenanceModelMastersResultPtr;
}