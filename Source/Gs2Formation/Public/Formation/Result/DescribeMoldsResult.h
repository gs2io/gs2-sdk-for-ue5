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
#include "../Model/Mold.h"

namespace Gs2::Formation::Result
{
    class GS2FORMATION_API FDescribeMoldsResult final : public TSharedFromThis<FDescribeMoldsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FMold>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeMoldsResult();
        FDescribeMoldsResult(
            const FDescribeMoldsResult& From
        );
        ~FDescribeMoldsResult() = default;

        TSharedPtr<FDescribeMoldsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FMold>>> Items);
        TSharedPtr<FDescribeMoldsResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeMoldsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FMold>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeMoldsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeMoldsResult, ESPMode::ThreadSafe> FDescribeMoldsResultPtr;
}