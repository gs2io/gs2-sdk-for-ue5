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
#include "../Model/CurrentCounterMaster.h"

namespace Gs2::GlobalCounter::Result
{
    class GS2GLOBALCOUNTER_API FUpdateCurrentCounterMasterResult final : public TSharedFromThis<FUpdateCurrentCounterMasterResult>
    {
        TSharedPtr<Model::FCurrentCounterMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUpdateCurrentCounterMasterResult();
        FUpdateCurrentCounterMasterResult(
            const FUpdateCurrentCounterMasterResult& From
        );
        ~FUpdateCurrentCounterMasterResult() = default;

        TSharedPtr<FUpdateCurrentCounterMasterResult> WithItem(const TSharedPtr<Model::FCurrentCounterMaster> Item);
        TSharedPtr<FUpdateCurrentCounterMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentCounterMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUpdateCurrentCounterMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateCurrentCounterMasterResult, ESPMode::ThreadSafe> FUpdateCurrentCounterMasterResultPtr;
}