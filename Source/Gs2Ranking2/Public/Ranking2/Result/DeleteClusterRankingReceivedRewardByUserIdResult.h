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
#include "../Model/ClusterRankingReceivedReward.h"

namespace Gs2::Ranking2::Result
{
    class GS2RANKING2_API FDeleteClusterRankingReceivedRewardByUserIdResult final : public TSharedFromThis<FDeleteClusterRankingReceivedRewardByUserIdResult>
    {
        TSharedPtr<Model::FClusterRankingReceivedReward> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteClusterRankingReceivedRewardByUserIdResult();
        FDeleteClusterRankingReceivedRewardByUserIdResult(
            const FDeleteClusterRankingReceivedRewardByUserIdResult& From
        );
        ~FDeleteClusterRankingReceivedRewardByUserIdResult() = default;

        TSharedPtr<FDeleteClusterRankingReceivedRewardByUserIdResult> WithItem(const TSharedPtr<Model::FClusterRankingReceivedReward> Item);
        TSharedPtr<FDeleteClusterRankingReceivedRewardByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FClusterRankingReceivedReward> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteClusterRankingReceivedRewardByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteClusterRankingReceivedRewardByUserIdResult, ESPMode::ThreadSafe> FDeleteClusterRankingReceivedRewardByUserIdResultPtr;
}