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
#include "../Model/EntryModelMaster.h"

namespace Gs2::Dictionary::Result
{
    class GS2DICTIONARY_API FDescribeEntryModelMastersResult final : public TSharedFromThis<FDescribeEntryModelMastersResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FEntryModelMaster>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeEntryModelMastersResult();
        FDescribeEntryModelMastersResult(
            const FDescribeEntryModelMastersResult& From
        );
        ~FDescribeEntryModelMastersResult() = default;

        TSharedPtr<FDescribeEntryModelMastersResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FEntryModelMaster>>> Items);
        TSharedPtr<FDescribeEntryModelMastersResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeEntryModelMastersResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FEntryModelMaster>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeEntryModelMastersResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeEntryModelMastersResult, ESPMode::ThreadSafe> FDescribeEntryModelMastersResultPtr;
}