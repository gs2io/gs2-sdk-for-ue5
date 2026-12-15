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
#include "../Model/CurrentExperienceMaster.h"

namespace Gs2::Experience::Result
{
    class GS2EXPERIENCE_API FUpdateCurrentExperienceMasterFromGitHubResult final : public TSharedFromThis<FUpdateCurrentExperienceMasterFromGitHubResult>
    {
        TSharedPtr<Model::FCurrentExperienceMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateCurrentExperienceMasterFromGitHubResult();
        FUpdateCurrentExperienceMasterFromGitHubResult(
            const FUpdateCurrentExperienceMasterFromGitHubResult& From
        );
        ~FUpdateCurrentExperienceMasterFromGitHubResult() = default;

        TSharedPtr<FUpdateCurrentExperienceMasterFromGitHubResult> WithItem(const TSharedPtr<Model::FCurrentExperienceMaster> Item);
        TSharedPtr<FUpdateCurrentExperienceMasterFromGitHubResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentExperienceMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateCurrentExperienceMasterFromGitHubResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCurrentExperienceMasterFromGitHubResult, ESPMode::ThreadSafe> FUpdateCurrentExperienceMasterFromGitHubResultPtr;
}