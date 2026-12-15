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
    class GS2EXPERIENCE_API FSetLevelSyncCapacityByStampSheetResult final : public TSharedFromThis<FSetLevelSyncCapacityByStampSheetResult>
    {
        TSharedPtr<Model::FLevelSync> ItemValue;
        TSharedPtr<Model::FLevelSync> OldValue;
        TSharedPtr<Model::FExperienceModel> ExperienceModelValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FSetLevelSyncCapacityByStampSheetResult();
        FSetLevelSyncCapacityByStampSheetResult(
            const FSetLevelSyncCapacityByStampSheetResult& From
        );
        ~FSetLevelSyncCapacityByStampSheetResult() = default;

        TSharedPtr<FSetLevelSyncCapacityByStampSheetResult> WithItem(const TSharedPtr<Model::FLevelSync> Item);
        TSharedPtr<FSetLevelSyncCapacityByStampSheetResult> WithOld(const TSharedPtr<Model::FLevelSync> Old);
        TSharedPtr<FSetLevelSyncCapacityByStampSheetResult> WithExperienceModel(const TSharedPtr<Model::FExperienceModel> ExperienceModel);
        TSharedPtr<FSetLevelSyncCapacityByStampSheetResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FLevelSync> GetItem() const;
        TSharedPtr<Model::FLevelSync> GetOld() const;
        TSharedPtr<Model::FExperienceModel> GetExperienceModel() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FSetLevelSyncCapacityByStampSheetResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSetLevelSyncCapacityByStampSheetResult, ESPMode::ThreadSafe> FSetLevelSyncCapacityByStampSheetResultPtr;
}