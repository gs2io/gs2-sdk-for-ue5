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
#include "../Model/Counter.h"

namespace Gs2::Limit::Result
{
    class GS2LIMIT_API FCountDownByUserIdResult final : public TSharedFromThis<FCountDownByUserIdResult>
    {
        TSharedPtr<Model::FCounter> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FCountDownByUserIdResult();
        FCountDownByUserIdResult(
            const FCountDownByUserIdResult& From
        );
        ~FCountDownByUserIdResult() = default;

        TSharedPtr<FCountDownByUserIdResult> WithItem(const TSharedPtr<Model::FCounter> Item);
        TSharedPtr<FCountDownByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCounter> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FCountDownByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FCountDownByUserIdResult, ESPMode::ThreadSafe> FCountDownByUserIdResultPtr;
}