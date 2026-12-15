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
#include "../Model/QuestModelMaster.h"

namespace Gs2::Quest::Result
{
    class GS2QUEST_API FDescribeQuestModelMastersResult final : public TSharedFromThis<FDescribeQuestModelMastersResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FQuestModelMaster>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDescribeQuestModelMastersResult();
        FDescribeQuestModelMastersResult(
            const FDescribeQuestModelMastersResult& From
        );
        ~FDescribeQuestModelMastersResult() = default;

        TSharedPtr<FDescribeQuestModelMastersResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FQuestModelMaster>>> Items);
        TSharedPtr<FDescribeQuestModelMastersResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FDescribeQuestModelMastersResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FQuestModelMaster>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDescribeQuestModelMastersResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeQuestModelMastersResult, ESPMode::ThreadSafe> FDescribeQuestModelMastersResultPtr;
}