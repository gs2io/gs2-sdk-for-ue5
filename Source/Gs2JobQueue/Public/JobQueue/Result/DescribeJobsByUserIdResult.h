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
#include "../Model/Job.h"

namespace Gs2::JobQueue::Result
{
    class GS2JOBQUEUE_API FDescribeJobsByUserIdResult final : public TSharedFromThis<FDescribeJobsByUserIdResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FJob>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeJobsByUserIdResult();
        FDescribeJobsByUserIdResult(
            const FDescribeJobsByUserIdResult& From
        );
        ~FDescribeJobsByUserIdResult() = default;

        TSharedPtr<FDescribeJobsByUserIdResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FJob>>> Items);
        TSharedPtr<FDescribeJobsByUserIdResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeJobsByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FJob>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeJobsByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeJobsByUserIdResult, ESPMode::ThreadSafe> FDescribeJobsByUserIdResultPtr;
}