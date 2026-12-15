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
#include "../Model/Complete.h"
#include "../Model/CompletedMissionTask.h"

namespace Gs2::Mission::Result
{
    class GS2MISSION_API FIncreaseByStampSheetResult final : public TSharedFromThis<FIncreaseByStampSheetResult>
    {
        TSharedPtr<Model::FCounter> ItemValue;
        TSharedPtr<TArray<TSharedPtr<Model::FComplete>>> ChangedCompletesValue;
        TSharedPtr<TArray<TSharedPtr<Model::FCompletedMissionTask>>> NewlyCompletedMissionTasksValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FIncreaseByStampSheetResult();
        FIncreaseByStampSheetResult(
            const FIncreaseByStampSheetResult& From
        );
        ~FIncreaseByStampSheetResult() = default;

        TSharedPtr<FIncreaseByStampSheetResult> WithItem(const TSharedPtr<Model::FCounter> Item);
        TSharedPtr<FIncreaseByStampSheetResult> WithChangedCompletes(const TSharedPtr<TArray<TSharedPtr<Model::FComplete>>> ChangedCompletes);
        TSharedPtr<FIncreaseByStampSheetResult> WithNewlyCompletedMissionTasks(const TSharedPtr<TArray<TSharedPtr<Model::FCompletedMissionTask>>> NewlyCompletedMissionTasks);
        TSharedPtr<FIncreaseByStampSheetResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCounter> GetItem() const;
        TSharedPtr<TArray<TSharedPtr<Model::FComplete>>> GetChangedCompletes() const;
        TSharedPtr<TArray<TSharedPtr<Model::FCompletedMissionTask>>> GetNewlyCompletedMissionTasks() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FIncreaseByStampSheetResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FIncreaseByStampSheetResult, ESPMode::ThreadSafe> FIncreaseByStampSheetResultPtr;
}