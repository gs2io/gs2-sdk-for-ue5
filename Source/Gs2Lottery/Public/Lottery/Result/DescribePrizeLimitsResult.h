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
#include "../Model/PrizeLimit.h"

namespace Gs2::Lottery::Result
{
    class GS2LOTTERY_API FDescribePrizeLimitsResult final : public TSharedFromThis<FDescribePrizeLimitsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FPrizeLimit>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribePrizeLimitsResult();
        FDescribePrizeLimitsResult(
            const FDescribePrizeLimitsResult& From
        );
        ~FDescribePrizeLimitsResult() = default;

        TSharedPtr<FDescribePrizeLimitsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FPrizeLimit>>> Items);
        TSharedPtr<FDescribePrizeLimitsResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribePrizeLimitsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FPrizeLimit>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribePrizeLimitsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribePrizeLimitsResult, ESPMode::ThreadSafe> FDescribePrizeLimitsResultPtr;
}