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
#include "../Model/Complete.h"
#include "../Model/AcquireAction.h"

namespace Gs2::Mission::Result
{
    class GS2MISSION_API FBatchReceiveByUserIdResult final : public TSharedFromThis<FBatchReceiveByUserIdResult>
    {
        TSharedPtr<Model::FComplete> ItemValue;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActionsValue;
        
    public:
        
        FBatchReceiveByUserIdResult();
        FBatchReceiveByUserIdResult(
            const FBatchReceiveByUserIdResult& From
        );
        ~FBatchReceiveByUserIdResult() = default;

        TSharedPtr<FBatchReceiveByUserIdResult> WithItem(const TSharedPtr<Model::FComplete> Item);
        TSharedPtr<FBatchReceiveByUserIdResult> WithRevertAcquireActions(const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions);

        TSharedPtr<Model::FComplete> GetItem() const;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> GetRevertAcquireActions() const;

        static TSharedPtr<FBatchReceiveByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FBatchReceiveByUserIdResult, ESPMode::ThreadSafe> FBatchReceiveByUserIdResultPtr;
}