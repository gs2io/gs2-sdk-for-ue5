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
#include "../Model/Guild.h"
#include "../Model/AcquireAction.h"

namespace Gs2::Guild::Result
{
    class GS2GUILD_API FDecreaseMaximumCurrentMaximumMemberCountResult final : public TSharedFromThis<FDecreaseMaximumCurrentMaximumMemberCountResult>
    {
        TSharedPtr<Model::FGuild> ItemValue;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActionsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDecreaseMaximumCurrentMaximumMemberCountResult();
        FDecreaseMaximumCurrentMaximumMemberCountResult(
            const FDecreaseMaximumCurrentMaximumMemberCountResult& From
        );
        ~FDecreaseMaximumCurrentMaximumMemberCountResult() = default;

        TSharedPtr<FDecreaseMaximumCurrentMaximumMemberCountResult> WithItem(const TSharedPtr<Model::FGuild> Item);
        TSharedPtr<FDecreaseMaximumCurrentMaximumMemberCountResult> WithRevertAcquireActions(const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions);
        TSharedPtr<FDecreaseMaximumCurrentMaximumMemberCountResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FGuild> GetItem() const;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> GetRevertAcquireActions() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDecreaseMaximumCurrentMaximumMemberCountResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDecreaseMaximumCurrentMaximumMemberCountResult, ESPMode::ThreadSafe> FDecreaseMaximumCurrentMaximumMemberCountResultPtr;
}