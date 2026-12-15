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
#include "../Model/UnusedBalance.h"

namespace Gs2::Money2::Result
{
    class GS2MONEY2_API FGetUnusedBalanceResult final : public TSharedFromThis<FGetUnusedBalanceResult>
    {
        TSharedPtr<Model::FUnusedBalance> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetUnusedBalanceResult();
        FGetUnusedBalanceResult(
            const FGetUnusedBalanceResult& From
        );
        ~FGetUnusedBalanceResult() = default;

        TSharedPtr<FGetUnusedBalanceResult> WithItem(const TSharedPtr<Model::FUnusedBalance> Item);
        TSharedPtr<FGetUnusedBalanceResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FUnusedBalance> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetUnusedBalanceResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetUnusedBalanceResult, ESPMode::ThreadSafe> FGetUnusedBalanceResultPtr;
}