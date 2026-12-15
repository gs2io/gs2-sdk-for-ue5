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
#include "../Model/ExperienceModel.h"

namespace Gs2::Experience::Result
{
    class GS2EXPERIENCE_API FDescribeExperienceModelsResult final : public TSharedFromThis<FDescribeExperienceModelsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FExperienceModel>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeExperienceModelsResult();
        FDescribeExperienceModelsResult(
            const FDescribeExperienceModelsResult& From
        );
        ~FDescribeExperienceModelsResult() = default;

        TSharedPtr<FDescribeExperienceModelsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FExperienceModel>>> Items);
        TSharedPtr<FDescribeExperienceModelsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FExperienceModel>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeExperienceModelsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeExperienceModelsResult, ESPMode::ThreadSafe> FDescribeExperienceModelsResultPtr;
}