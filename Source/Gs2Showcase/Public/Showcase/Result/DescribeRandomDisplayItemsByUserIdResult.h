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
#include "../Model/RandomDisplayItem.h"

namespace Gs2::Showcase::Result
{
    class GS2SHOWCASE_API FDescribeRandomDisplayItemsByUserIdResult final : public TSharedFromThis<FDescribeRandomDisplayItemsByUserIdResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FRandomDisplayItem>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeRandomDisplayItemsByUserIdResult();
        FDescribeRandomDisplayItemsByUserIdResult(
            const FDescribeRandomDisplayItemsByUserIdResult& From
        );
        ~FDescribeRandomDisplayItemsByUserIdResult() = default;

        TSharedPtr<FDescribeRandomDisplayItemsByUserIdResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FRandomDisplayItem>>> Items);
        TSharedPtr<FDescribeRandomDisplayItemsByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FRandomDisplayItem>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeRandomDisplayItemsByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeRandomDisplayItemsByUserIdResult, ESPMode::ThreadSafe> FDescribeRandomDisplayItemsByUserIdResultPtr;
}