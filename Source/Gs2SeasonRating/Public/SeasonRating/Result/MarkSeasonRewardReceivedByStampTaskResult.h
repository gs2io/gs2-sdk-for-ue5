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
#include "../Model/ReceivedSeasonReward.h"

namespace Gs2::SeasonRating::Result
{
    class GS2SEASONRATING_API FMarkSeasonRewardReceivedByStampTaskResult final : public TSharedFromThis<FMarkSeasonRewardReceivedByStampTaskResult>
    {
        TSharedPtr<Model::FReceivedSeasonReward> ItemValue;
        TOptional<FString> NewContextStackValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FMarkSeasonRewardReceivedByStampTaskResult();
        FMarkSeasonRewardReceivedByStampTaskResult(
            const FMarkSeasonRewardReceivedByStampTaskResult& From
        );
        ~FMarkSeasonRewardReceivedByStampTaskResult() = default;

        TSharedPtr<FMarkSeasonRewardReceivedByStampTaskResult> WithItem(const TSharedPtr<Model::FReceivedSeasonReward> Item);
        TSharedPtr<FMarkSeasonRewardReceivedByStampTaskResult> WithNewContextStack(const TOptional<FString> NewContextStack);
        TSharedPtr<FMarkSeasonRewardReceivedByStampTaskResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FReceivedSeasonReward> GetItem() const;
        TOptional<FString> GetNewContextStack() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FMarkSeasonRewardReceivedByStampTaskResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FMarkSeasonRewardReceivedByStampTaskResult, ESPMode::ThreadSafe> FMarkSeasonRewardReceivedByStampTaskResultPtr;
}