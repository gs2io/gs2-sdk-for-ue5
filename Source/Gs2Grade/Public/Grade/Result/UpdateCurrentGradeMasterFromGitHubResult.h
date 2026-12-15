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
#include "../Model/CurrentGradeMaster.h"

namespace Gs2::Grade::Result
{
    class GS2GRADE_API FUpdateCurrentGradeMasterFromGitHubResult final : public TSharedFromThis<FUpdateCurrentGradeMasterFromGitHubResult>
    {
        TSharedPtr<Model::FCurrentGradeMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateCurrentGradeMasterFromGitHubResult();
        FUpdateCurrentGradeMasterFromGitHubResult(
            const FUpdateCurrentGradeMasterFromGitHubResult& From
        );
        ~FUpdateCurrentGradeMasterFromGitHubResult() = default;

        TSharedPtr<FUpdateCurrentGradeMasterFromGitHubResult> WithItem(const TSharedPtr<Model::FCurrentGradeMaster> Item);
        TSharedPtr<FUpdateCurrentGradeMasterFromGitHubResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentGradeMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateCurrentGradeMasterFromGitHubResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCurrentGradeMasterFromGitHubResult, ESPMode::ThreadSafe> FUpdateCurrentGradeMasterFromGitHubResultPtr;
}