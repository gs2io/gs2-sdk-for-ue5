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
#include "../Model/CurrentBuffMaster.h"

namespace Gs2::Buff::Result
{
    class GS2BUFF_API FUpdateCurrentBuffMasterFromGitHubResult final : public TSharedFromThis<FUpdateCurrentBuffMasterFromGitHubResult>
    {
        TSharedPtr<Model::FCurrentBuffMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateCurrentBuffMasterFromGitHubResult();
        FUpdateCurrentBuffMasterFromGitHubResult(
            const FUpdateCurrentBuffMasterFromGitHubResult& From
        );
        ~FUpdateCurrentBuffMasterFromGitHubResult() = default;

        TSharedPtr<FUpdateCurrentBuffMasterFromGitHubResult> WithItem(const TSharedPtr<Model::FCurrentBuffMaster> Item);
        TSharedPtr<FUpdateCurrentBuffMasterFromGitHubResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentBuffMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateCurrentBuffMasterFromGitHubResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCurrentBuffMasterFromGitHubResult, ESPMode::ThreadSafe> FUpdateCurrentBuffMasterFromGitHubResultPtr;
}