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
#include "../Model/CurrentRankingMaster.h"

namespace Gs2::Ranking2::Result
{
    class GS2RANKING2_API FUpdateCurrentRankingMasterFromGitHubResult final : public TSharedFromThis<FUpdateCurrentRankingMasterFromGitHubResult>
    {
        TSharedPtr<Model::FCurrentRankingMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateCurrentRankingMasterFromGitHubResult();
        FUpdateCurrentRankingMasterFromGitHubResult(
            const FUpdateCurrentRankingMasterFromGitHubResult& From
        );
        ~FUpdateCurrentRankingMasterFromGitHubResult() = default;

        TSharedPtr<FUpdateCurrentRankingMasterFromGitHubResult> WithItem(const TSharedPtr<Model::FCurrentRankingMaster> Item);
        TSharedPtr<FUpdateCurrentRankingMasterFromGitHubResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentRankingMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateCurrentRankingMasterFromGitHubResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCurrentRankingMasterFromGitHubResult, ESPMode::ThreadSafe> FUpdateCurrentRankingMasterFromGitHubResultPtr;
}