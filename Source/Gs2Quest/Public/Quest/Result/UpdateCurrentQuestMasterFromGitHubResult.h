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
#include "../Model/CurrentQuestMaster.h"

namespace Gs2::Quest::Result
{
    class GS2QUEST_API FUpdateCurrentQuestMasterFromGitHubResult final : public TSharedFromThis<FUpdateCurrentQuestMasterFromGitHubResult>
    {
        TSharedPtr<Model::FCurrentQuestMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateCurrentQuestMasterFromGitHubResult();
        FUpdateCurrentQuestMasterFromGitHubResult(
            const FUpdateCurrentQuestMasterFromGitHubResult& From
        );
        ~FUpdateCurrentQuestMasterFromGitHubResult() = default;

        TSharedPtr<FUpdateCurrentQuestMasterFromGitHubResult> WithItem(const TSharedPtr<Model::FCurrentQuestMaster> Item);
        TSharedPtr<FUpdateCurrentQuestMasterFromGitHubResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentQuestMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateCurrentQuestMasterFromGitHubResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCurrentQuestMasterFromGitHubResult, ESPMode::ThreadSafe> FUpdateCurrentQuestMasterFromGitHubResultPtr;
}