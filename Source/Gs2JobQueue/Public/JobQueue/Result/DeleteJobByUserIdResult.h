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
#include "../Model/Job.h"
#include "../Model/AcquireAction.h"

namespace Gs2::JobQueue::Result
{
    class GS2JOBQUEUE_API FDeleteJobByUserIdResult final : public TSharedFromThis<FDeleteJobByUserIdResult>
    {
        TSharedPtr<Model::FJob> ItemValue;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActionsValue;
        
    public:
        
        FDeleteJobByUserIdResult();
        FDeleteJobByUserIdResult(
            const FDeleteJobByUserIdResult& From
        );
        ~FDeleteJobByUserIdResult() = default;

        TSharedPtr<FDeleteJobByUserIdResult> WithItem(const TSharedPtr<Model::FJob> Item);
        TSharedPtr<FDeleteJobByUserIdResult> WithRevertAcquireActions(const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions);

        TSharedPtr<Model::FJob> GetItem() const;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> GetRevertAcquireActions() const;

        static TSharedPtr<FDeleteJobByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteJobByUserIdResult, ESPMode::ThreadSafe> FDeleteJobByUserIdResultPtr;
}