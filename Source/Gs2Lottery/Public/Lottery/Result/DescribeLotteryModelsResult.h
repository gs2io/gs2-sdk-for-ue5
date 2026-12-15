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
#include "../Model/LotteryModel.h"

namespace Gs2::Lottery::Result
{
    class GS2LOTTERY_API FDescribeLotteryModelsResult final : public TSharedFromThis<FDescribeLotteryModelsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FLotteryModel>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeLotteryModelsResult();
        FDescribeLotteryModelsResult(
            const FDescribeLotteryModelsResult& From
        );
        ~FDescribeLotteryModelsResult() = default;

        TSharedPtr<FDescribeLotteryModelsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FLotteryModel>>> Items);
        TSharedPtr<FDescribeLotteryModelsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FLotteryModel>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeLotteryModelsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeLotteryModelsResult, ESPMode::ThreadSafe> FDescribeLotteryModelsResultPtr;
}