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
#include "../Model/EventMaster.h"

namespace Gs2::Schedule::Result
{
    class GS2SCHEDULE_API FDescribeEventMastersResult final : public TSharedFromThis<FDescribeEventMastersResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FEventMaster>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeEventMastersResult();
        FDescribeEventMastersResult(
            const FDescribeEventMastersResult& From
        );
        ~FDescribeEventMastersResult() = default;

        TSharedPtr<FDescribeEventMastersResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FEventMaster>>> Items);
        TSharedPtr<FDescribeEventMastersResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeEventMastersResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FEventMaster>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeEventMastersResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeEventMastersResult, ESPMode::ThreadSafe> FDescribeEventMastersResultPtr;
}