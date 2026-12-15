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
#include "../Model/GuildModel.h"

namespace Gs2::Guild::Result
{
    class GS2GUILD_API FDescribeGuildModelsResult final : public TSharedFromThis<FDescribeGuildModelsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FGuildModel>>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeGuildModelsResult();
        FDescribeGuildModelsResult(
            const FDescribeGuildModelsResult& From
        );
        ~FDescribeGuildModelsResult() = default;

        TSharedPtr<FDescribeGuildModelsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FGuildModel>>> Items);
        TSharedPtr<FDescribeGuildModelsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FGuildModel>>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeGuildModelsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeGuildModelsResult, ESPMode::ThreadSafe> FDescribeGuildModelsResultPtr;
}