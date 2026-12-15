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
    class GS2FORMATION_API FDescribeMoldsByUserIdResult final : public TSharedFromThis<FDescribeMoldsByUserIdResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FMold>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeMoldsByUserIdResult();
        FDescribeMoldsByUserIdResult(
            const FDescribeMoldsByUserIdResult& From
        );
        ~FDescribeMoldsByUserIdResult() = default;

        TSharedPtr<FDescribeMoldsByUserIdResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FMold>>> Items);
        TSharedPtr<FDescribeMoldsByUserIdResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeMoldsByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FMold>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeMoldsByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeMoldsByUserIdResult, ESPMode::ThreadSafe> FDescribeMoldsByUserIdResultPtr;
}