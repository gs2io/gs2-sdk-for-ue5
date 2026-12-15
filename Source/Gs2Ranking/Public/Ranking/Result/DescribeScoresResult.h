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
#include "../Model/Score.h"

namespace Gs2::Ranking::Result
{
    class GS2RANKING_API FDescribeScoresResult final : public TSharedFromThis<FDescribeScoresResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FScore>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeScoresResult();
        FDescribeScoresResult(
            const FDescribeScoresResult& From
        );
        ~FDescribeScoresResult() = default;

        TSharedPtr<FDescribeScoresResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FScore>>> Items);
        TSharedPtr<FDescribeScoresResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeScoresResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FScore>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeScoresResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeScoresResult, ESPMode::ThreadSafe> FDescribeScoresResultPtr;
}