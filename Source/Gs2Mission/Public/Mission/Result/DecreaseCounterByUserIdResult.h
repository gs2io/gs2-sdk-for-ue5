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
#include "../Model/AcquireAction.h"

namespace Gs2::Mission::Result
{
    class GS2MISSION_API FDecreaseCounterByUserIdResult final : public TSharedFromThis<FDecreaseCounterByUserIdResult>
    {
        TSharedPtr<Model::FCounter> ItemValue;
        TSharedPtr<TArray<TSharedPtr<Model::FComplete>>> ChangedCompletesValue;
        TSharedPtr<TArray<TSharedPtr<Model::FCompletedMissionTask>>> NewlyCompletedMissionTasksValue;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActionsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDecreaseCounterByUserIdResult();
        FDecreaseCounterByUserIdResult(
            const FDecreaseCounterByUserIdResult& From
        );
        ~FDecreaseCounterByUserIdResult() = default;

        TSharedPtr<FDecreaseCounterByUserIdResult> WithItem(const TSharedPtr<Model::FCounter> Item);
        TSharedPtr<FDecreaseCounterByUserIdResult> WithChangedCompletes(const TSharedPtr<TArray<TSharedPtr<Model::FComplete>>> ChangedCompletes);
        TSharedPtr<FDecreaseCounterByUserIdResult> WithNewlyCompletedMissionTasks(const TSharedPtr<TArray<TSharedPtr<Model::FCompletedMissionTask>>> NewlyCompletedMissionTasks);
        TSharedPtr<FDecreaseCounterByUserIdResult> WithRevertAcquireActions(const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions);
        TSharedPtr<FDecreaseCounterByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCounter> GetItem() const;
        TSharedPtr<TArray<TSharedPtr<Model::FComplete>>> GetChangedCompletes() const;
        TSharedPtr<TArray<TSharedPtr<Model::FCompletedMissionTask>>> GetNewlyCompletedMissionTasks() const;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> GetRevertAcquireActions() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDecreaseCounterByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDecreaseCounterByUserIdResult, ESPMode::ThreadSafe> FDecreaseCounterByUserIdResultPtr;
}