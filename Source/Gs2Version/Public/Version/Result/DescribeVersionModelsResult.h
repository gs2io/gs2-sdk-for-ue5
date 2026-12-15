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
#include "../Model/VersionModel.h"

namespace Gs2::Version::Result
{
    class GS2VERSION_API FDescribeVersionModelsResult final : public TSharedFromThis<FDescribeVersionModelsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FVersionModel>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeVersionModelsResult();
        FDescribeVersionModelsResult(
            const FDescribeVersionModelsResult& From
        );
        ~FDescribeVersionModelsResult() = default;

        TSharedPtr<FDescribeVersionModelsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FVersionModel>>> Items);
        TSharedPtr<FDescribeVersionModelsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FVersionModel>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeVersionModelsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeVersionModelsResult, ESPMode::ThreadSafe> FDescribeVersionModelsResultPtr;
}