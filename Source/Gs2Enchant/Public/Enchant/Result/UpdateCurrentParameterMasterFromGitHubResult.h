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
#include "../Model/CurrentParameterMaster.h"

namespace Gs2::Enchant::Result
{
    class GS2ENCHANT_API FUpdateCurrentParameterMasterFromGitHubResult final : public TSharedFromThis<FUpdateCurrentParameterMasterFromGitHubResult>
    {
        TSharedPtr<Model::FCurrentParameterMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateCurrentParameterMasterFromGitHubResult();
        FUpdateCurrentParameterMasterFromGitHubResult(
            const FUpdateCurrentParameterMasterFromGitHubResult& From
        );
        ~FUpdateCurrentParameterMasterFromGitHubResult() = default;

        TSharedPtr<FUpdateCurrentParameterMasterFromGitHubResult> WithItem(const TSharedPtr<Model::FCurrentParameterMaster> Item);
        TSharedPtr<FUpdateCurrentParameterMasterFromGitHubResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentParameterMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateCurrentParameterMasterFromGitHubResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCurrentParameterMasterFromGitHubResult, ESPMode::ThreadSafe> FUpdateCurrentParameterMasterFromGitHubResultPtr;
}