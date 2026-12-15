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
#include "../Model/Stack.h"

namespace Gs2::Deploy::Result
{
    class GS2DEPLOY_API FDeleteStackResourcesResult final : public TSharedFromThis<FDeleteStackResourcesResult>
    {
        TSharedPtr<Model::FStack> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteStackResourcesResult();
        FDeleteStackResourcesResult(
            const FDeleteStackResourcesResult& From
        );
        ~FDeleteStackResourcesResult() = default;

        TSharedPtr<FDeleteStackResourcesResult> WithItem(const TSharedPtr<Model::FStack> Item);
        TSharedPtr<FDeleteStackResourcesResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStack> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteStackResourcesResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteStackResourcesResult, ESPMode::ThreadSafe> FDeleteStackResourcesResultPtr;
}