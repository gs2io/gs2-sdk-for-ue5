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
#include "../Model/PostBan.h"

namespace Gs2::Chat::Result
{
    class GS2CHAT_API FDescribePostBansByUserIdResult final : public TSharedFromThis<FDescribePostBansByUserIdResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FPostBan>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribePostBansByUserIdResult();
        FDescribePostBansByUserIdResult(
            const FDescribePostBansByUserIdResult& From
        );
        ~FDescribePostBansByUserIdResult() = default;

        TSharedPtr<FDescribePostBansByUserIdResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FPostBan>>> Items);
        TSharedPtr<FDescribePostBansByUserIdResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribePostBansByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FPostBan>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribePostBansByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribePostBansByUserIdResult, ESPMode::ThreadSafe> FDescribePostBansByUserIdResultPtr;
}