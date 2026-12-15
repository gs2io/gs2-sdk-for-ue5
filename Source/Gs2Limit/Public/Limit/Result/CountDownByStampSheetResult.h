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
    class GS2LIMIT_API FCountDownByStampSheetResult final : public TSharedFromThis<FCountDownByStampSheetResult>
    {
        TSharedPtr<Model::FCounter> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FCountDownByStampSheetResult();
        FCountDownByStampSheetResult(
            const FCountDownByStampSheetResult& From
        );
        ~FCountDownByStampSheetResult() = default;

        TSharedPtr<FCountDownByStampSheetResult> WithItem(const TSharedPtr<Model::FCounter> Item);
        TSharedPtr<FCountDownByStampSheetResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCounter> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FCountDownByStampSheetResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FCountDownByStampSheetResult, ESPMode::ThreadSafe> FCountDownByStampSheetResultPtr;
}