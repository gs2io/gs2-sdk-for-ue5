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
#include "../Model/GradeModel.h"

namespace Gs2::Grade::Result
{
    class GS2GRADE_API FDescribeGradeModelsResult final : public TSharedFromThis<FDescribeGradeModelsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FGradeModel>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeGradeModelsResult();
        FDescribeGradeModelsResult(
            const FDescribeGradeModelsResult& From
        );
        ~FDescribeGradeModelsResult() = default;

        TSharedPtr<FDescribeGradeModelsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FGradeModel>>> Items);
        TSharedPtr<FDescribeGradeModelsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FGradeModel>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeGradeModelsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeGradeModelsResult, ESPMode::ThreadSafe> FDescribeGradeModelsResultPtr;
}