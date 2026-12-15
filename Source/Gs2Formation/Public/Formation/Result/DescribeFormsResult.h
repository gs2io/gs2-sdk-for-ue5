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
#include "../Model/Form.h"

namespace Gs2::Formation::Result
{
    class GS2FORMATION_API FDescribeFormsResult final : public TSharedFromThis<FDescribeFormsResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FForm>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeFormsResult();
        FDescribeFormsResult(
            const FDescribeFormsResult& From
        );
        ~FDescribeFormsResult() = default;

        TSharedPtr<FDescribeFormsResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FForm>>> Items);
        TSharedPtr<FDescribeFormsResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeFormsResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FForm>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeFormsResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeFormsResult, ESPMode::ThreadSafe> FDescribeFormsResultPtr;
}