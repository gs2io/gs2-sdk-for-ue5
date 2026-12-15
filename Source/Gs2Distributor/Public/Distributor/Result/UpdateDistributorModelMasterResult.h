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
#include "../Model/DistributorModelMaster.h"

namespace Gs2::Distributor::Result
{
    class GS2DISTRIBUTOR_API FUpdateDistributorModelMasterResult final : public TSharedFromThis<FUpdateDistributorModelMasterResult>
    {
        TSharedPtr<Model::FDistributorModelMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateDistributorModelMasterResult();
        FUpdateDistributorModelMasterResult(
            const FUpdateDistributorModelMasterResult& From
        );
        ~FUpdateDistributorModelMasterResult() = default;

        TSharedPtr<FUpdateDistributorModelMasterResult> WithItem(const TSharedPtr<Model::FDistributorModelMaster> Item);
        TSharedPtr<FUpdateDistributorModelMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FDistributorModelMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateDistributorModelMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateDistributorModelMasterResult, ESPMode::ThreadSafe> FUpdateDistributorModelMasterResultPtr;
}