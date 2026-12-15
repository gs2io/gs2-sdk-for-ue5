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
#include "../Model/Like.h"

namespace Gs2::Dictionary::Result
{
    class GS2DICTIONARY_API FDescribeLikesResult final : public TSharedFromThis<FDescribeLikesResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FLike>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeLikesResult();
        FDescribeLikesResult(
            const FDescribeLikesResult& From
        );
        ~FDescribeLikesResult() = default;

        TSharedPtr<FDescribeLikesResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FLike>>> Items);
        TSharedPtr<FDescribeLikesResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeLikesResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FLike>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeLikesResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeLikesResult, ESPMode::ThreadSafe> FDescribeLikesResultPtr;
}