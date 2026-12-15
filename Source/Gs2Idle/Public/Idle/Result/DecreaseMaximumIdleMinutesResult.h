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
#include "../Model/AcquireAction.h"

namespace Gs2::Idle::Result
{
    class GS2IDLE_API FDecreaseMaximumIdleMinutesResult final : public TSharedFromThis<FDecreaseMaximumIdleMinutesResult>
    {
        TSharedPtr<Model::FStatus> ItemValue;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActionsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDecreaseMaximumIdleMinutesResult();
        FDecreaseMaximumIdleMinutesResult(
            const FDecreaseMaximumIdleMinutesResult& From
        );
        ~FDecreaseMaximumIdleMinutesResult() = default;

        TSharedPtr<FDecreaseMaximumIdleMinutesResult> WithItem(const TSharedPtr<Model::FStatus> Item);
        TSharedPtr<FDecreaseMaximumIdleMinutesResult> WithRevertAcquireActions(const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions);
        TSharedPtr<FDecreaseMaximumIdleMinutesResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStatus> GetItem() const;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> GetRevertAcquireActions() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDecreaseMaximumIdleMinutesResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDecreaseMaximumIdleMinutesResult, ESPMode::ThreadSafe> FDecreaseMaximumIdleMinutesResultPtr;
}