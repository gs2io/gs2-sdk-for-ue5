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
#include "../Model/Status.h"

namespace Gs2::Experience::Result
{
    class GS2EXPERIENCE_API FAddRankCapByStampSheetResult final : public TSharedFromThis<FAddRankCapByStampSheetResult>
    {
        TSharedPtr<Model::FStatus> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FAddRankCapByStampSheetResult();
        FAddRankCapByStampSheetResult(
            const FAddRankCapByStampSheetResult& From
        );
        ~FAddRankCapByStampSheetResult() = default;

        TSharedPtr<FAddRankCapByStampSheetResult> WithItem(const TSharedPtr<Model::FStatus> Item);
        TSharedPtr<FAddRankCapByStampSheetResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStatus> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FAddRankCapByStampSheetResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FAddRankCapByStampSheetResult, ESPMode::ThreadSafe> FAddRankCapByStampSheetResultPtr;
}