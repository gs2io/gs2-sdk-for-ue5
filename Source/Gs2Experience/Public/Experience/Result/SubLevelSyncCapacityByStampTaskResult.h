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
    class GS2EXPERIENCE_API FSubLevelSyncCapacityByStampTaskResult final : public TSharedFromThis<FSubLevelSyncCapacityByStampTaskResult>
    {
        TSharedPtr<Model::FLevelSync> ItemValue;
        TSharedPtr<Model::FExperienceModel> ExperienceModelValue;
        TOptional<FString> NewContextStackValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FSubLevelSyncCapacityByStampTaskResult();
        FSubLevelSyncCapacityByStampTaskResult(
            const FSubLevelSyncCapacityByStampTaskResult& From
        );
        ~FSubLevelSyncCapacityByStampTaskResult() = default;

        TSharedPtr<FSubLevelSyncCapacityByStampTaskResult> WithItem(const TSharedPtr<Model::FLevelSync> Item);
        TSharedPtr<FSubLevelSyncCapacityByStampTaskResult> WithExperienceModel(const TSharedPtr<Model::FExperienceModel> ExperienceModel);
        TSharedPtr<FSubLevelSyncCapacityByStampTaskResult> WithNewContextStack(const TOptional<FString> NewContextStack);
        TSharedPtr<FSubLevelSyncCapacityByStampTaskResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FLevelSync> GetItem() const;
        TSharedPtr<Model::FExperienceModel> GetExperienceModel() const;
        TOptional<FString> GetNewContextStack() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FSubLevelSyncCapacityByStampTaskResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSubLevelSyncCapacityByStampTaskResult, ESPMode::ThreadSafe> FSubLevelSyncCapacityByStampTaskResultPtr;
}