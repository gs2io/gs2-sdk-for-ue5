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
#include "../Model/RevocationResult.h"

namespace Gs2::Account::Result
{
    class GS2ACCOUNT_API FDescribeRevocationResultsResult final : public TSharedFromThis<FDescribeRevocationResultsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FRevocationResult>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeRevocationResultsResult();
        FDescribeRevocationResultsResult(
            const FDescribeRevocationResultsResult& From
        );
        ~FDescribeRevocationResultsResult() = default;

        TSharedPtr<FDescribeRevocationResultsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FRevocationResult>>> Items);
        TSharedPtr<FDescribeRevocationResultsResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeRevocationResultsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FRevocationResult>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeRevocationResultsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeRevocationResultsResult, ESPMode::ThreadSafe> FDescribeRevocationResultsResultPtr;
}