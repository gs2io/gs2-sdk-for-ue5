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
    class GS2GLOBALCOUNTER_API FGetCurrentCounterMasterResult final : public TSharedFromThis<FGetCurrentCounterMasterResult>
    {
        TSharedPtr<Model::FCurrentCounterMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetCurrentCounterMasterResult();
        FGetCurrentCounterMasterResult(
            const FGetCurrentCounterMasterResult& From
        );
        ~FGetCurrentCounterMasterResult() = default;

        TSharedPtr<FGetCurrentCounterMasterResult> WithItem(const TSharedPtr<Model::FCurrentCounterMaster> Item);
        TSharedPtr<FGetCurrentCounterMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCurrentCounterMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetCurrentCounterMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetCurrentCounterMasterResult, ESPMode::ThreadSafe> FGetCurrentCounterMasterResultPtr;
}