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

namespace Gs2::Idle::Result
{
    class GS2IDLE_API FSetMaximumIdleMinutesByUserIdResult final : public TSharedFromThis<FSetMaximumIdleMinutesByUserIdResult>
    {
        TSharedPtr<Model::FStatus> ItemValue;
        TSharedPtr<Model::FStatus> OldValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FSetMaximumIdleMinutesByUserIdResult();
        FSetMaximumIdleMinutesByUserIdResult(
            const FSetMaximumIdleMinutesByUserIdResult& From
        );
        ~FSetMaximumIdleMinutesByUserIdResult() = default;

        TSharedPtr<FSetMaximumIdleMinutesByUserIdResult> WithItem(const TSharedPtr<Model::FStatus> Item);
        TSharedPtr<FSetMaximumIdleMinutesByUserIdResult> WithOld(const TSharedPtr<Model::FStatus> Old);
        TSharedPtr<FSetMaximumIdleMinutesByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStatus> GetItem() const;
        TSharedPtr<Model::FStatus> GetOld() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FSetMaximumIdleMinutesByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSetMaximumIdleMinutesByUserIdResult, ESPMode::ThreadSafe> FSetMaximumIdleMinutesByUserIdResultPtr;
}