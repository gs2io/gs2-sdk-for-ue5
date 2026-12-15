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
#include "../Model/Complete.h"

namespace Gs2::Mission::Result
{
    class GS2MISSION_API FDeleteCompleteByUserIdResult final : public TSharedFromThis<FDeleteCompleteByUserIdResult>
    {
        TSharedPtr<Model::FComplete> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteCompleteByUserIdResult();
        FDeleteCompleteByUserIdResult(
            const FDeleteCompleteByUserIdResult& From
        );
        ~FDeleteCompleteByUserIdResult() = default;

        TSharedPtr<FDeleteCompleteByUserIdResult> WithItem(const TSharedPtr<Model::FComplete> Item);
        TSharedPtr<FDeleteCompleteByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FComplete> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteCompleteByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteCompleteByUserIdResult, ESPMode::ThreadSafe> FDeleteCompleteByUserIdResultPtr;
}