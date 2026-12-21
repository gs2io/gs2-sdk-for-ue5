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
#include "../Model/Participation.h"

namespace Gs2::SeasonRating::Result
{
    class GS2SEASONRATING_API FDescribeParticipationsResult final : public TSharedFromThis<FDescribeParticipationsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FParticipation>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeParticipationsResult();
        FDescribeParticipationsResult(
            const FDescribeParticipationsResult& From
        );
        ~FDescribeParticipationsResult() = default;

        TSharedPtr<FDescribeParticipationsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FParticipation>>> Items);
        TSharedPtr<FDescribeParticipationsResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeParticipationsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FParticipation>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeParticipationsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeParticipationsResult, ESPMode::ThreadSafe> FDescribeParticipationsResultPtr;
}