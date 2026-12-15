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
#include "../Model/LevelSync.h"
#include "../Model/ExperienceModel.h"

namespace Gs2::Experience::Result
{
    class GS2EXPERIENCE_API FAddLevelSyncCapacityByStampSheetResult final : public TSharedFromThis<FAddLevelSyncCapacityByStampSheetResult>
    {
        TSharedPtr<Model::FLevelSync> ItemValue;
        TSharedPtr<Model::FExperienceModel> ExperienceModelValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FAddLevelSyncCapacityByStampSheetResult();
        FAddLevelSyncCapacityByStampSheetResult(
            const FAddLevelSyncCapacityByStampSheetResult& From
        );
        ~FAddLevelSyncCapacityByStampSheetResult() = default;

        TSharedPtr<FAddLevelSyncCapacityByStampSheetResult> WithItem(const TSharedPtr<Model::FLevelSync> Item);
        TSharedPtr<FAddLevelSyncCapacityByStampSheetResult> WithExperienceModel(const TSharedPtr<Model::FExperienceModel> ExperienceModel);
        TSharedPtr<FAddLevelSyncCapacityByStampSheetResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FLevelSync> GetItem() const;
        TSharedPtr<Model::FExperienceModel> GetExperienceModel() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FAddLevelSyncCapacityByStampSheetResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FAddLevelSyncCapacityByStampSheetResult, ESPMode::ThreadSafe> FAddLevelSyncCapacityByStampSheetResultPtr;
}