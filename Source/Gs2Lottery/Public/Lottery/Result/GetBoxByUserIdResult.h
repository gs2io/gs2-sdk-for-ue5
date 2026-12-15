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
#include "../Model/BoxItems.h"

namespace Gs2::Lottery::Result
{
    class GS2LOTTERY_API FGetBoxByUserIdResult final : public TSharedFromThis<FGetBoxByUserIdResult>
    {
        TSharedPtr<Model::FBoxItems> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetBoxByUserIdResult();
        FGetBoxByUserIdResult(
            const FGetBoxByUserIdResult& From
        );
        ~FGetBoxByUserIdResult() = default;

        TSharedPtr<FGetBoxByUserIdResult> WithItem(const TSharedPtr<Model::FBoxItems> Item);
        TSharedPtr<FGetBoxByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FBoxItems> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetBoxByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetBoxByUserIdResult, ESPMode::ThreadSafe> FGetBoxByUserIdResultPtr;
}