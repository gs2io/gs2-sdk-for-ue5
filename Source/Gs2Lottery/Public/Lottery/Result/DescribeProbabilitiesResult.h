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
#include "../Model/Probability.h"

namespace Gs2::Lottery::Result
{
    class GS2LOTTERY_API FDescribeProbabilitiesResult final : public TSharedFromThis<FDescribeProbabilitiesResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FProbability>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeProbabilitiesResult();
        FDescribeProbabilitiesResult(
            const FDescribeProbabilitiesResult& From
        );
        ~FDescribeProbabilitiesResult() = default;

        TSharedPtr<FDescribeProbabilitiesResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FProbability>>> Items);
        TSharedPtr<FDescribeProbabilitiesResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FProbability>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeProbabilitiesResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeProbabilitiesResult, ESPMode::ThreadSafe> FDescribeProbabilitiesResultPtr;
}