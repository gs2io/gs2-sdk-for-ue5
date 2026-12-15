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
#include "../Model/Entry.h"

namespace Gs2::Dictionary::Result
{
    class GS2DICTIONARY_API FDeleteEntriesByStampTaskResult final : public TSharedFromThis<FDeleteEntriesByStampTaskResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FEntry>>> ItemsValue;
        TOptional<FString> NewContextStackValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteEntriesByStampTaskResult();
        FDeleteEntriesByStampTaskResult(
            const FDeleteEntriesByStampTaskResult& From
        );
        ~FDeleteEntriesByStampTaskResult() = default;

        TSharedPtr<FDeleteEntriesByStampTaskResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FEntry>>> Items);
        TSharedPtr<FDeleteEntriesByStampTaskResult> WithNewContextStack(const TOptional<FString> NewContextStack);
        TSharedPtr<FDeleteEntriesByStampTaskResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FEntry>>> GetItems() const;
        TOptional<FString> GetNewContextStack() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteEntriesByStampTaskResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteEntriesByStampTaskResult, ESPMode::ThreadSafe> FDeleteEntriesByStampTaskResultPtr;
}