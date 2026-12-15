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
#include "../Model/StateMachineMaster.h"

namespace Gs2::StateMachine::Result
{
    class GS2STATEMACHINE_API FGetStateMachineMasterResult final : public TSharedFromThis<FGetStateMachineMasterResult>
    {
        TSharedPtr<Model::FStateMachineMaster> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetStateMachineMasterResult();
        FGetStateMachineMasterResult(
            const FGetStateMachineMasterResult& From
        );
        ~FGetStateMachineMasterResult() = default;

        TSharedPtr<FGetStateMachineMasterResult> WithItem(const TSharedPtr<Model::FStateMachineMaster> Item);
        TSharedPtr<FGetStateMachineMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStateMachineMaster> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetStateMachineMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetStateMachineMasterResult, ESPMode::ThreadSafe> FGetStateMachineMasterResultPtr;
}