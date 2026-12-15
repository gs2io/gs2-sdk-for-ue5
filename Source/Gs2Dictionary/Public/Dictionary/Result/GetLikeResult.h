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
#include "../Model/Like.h"

namespace Gs2::Dictionary::Result
{
    class GS2DICTIONARY_API FGetLikeResult final : public TSharedFromThis<FGetLikeResult>
    {
        TSharedPtr<Model::FLike> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetLikeResult();
        FGetLikeResult(
            const FGetLikeResult& From
        );
        ~FGetLikeResult() = default;

        TSharedPtr<FGetLikeResult> WithItem(const TSharedPtr<Model::FLike> Item);
        TSharedPtr<FGetLikeResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FLike> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetLikeResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetLikeResult, ESPMode::ThreadSafe> FGetLikeResultPtr;
}