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
#include "../Model/ReceiveMemberRequest.h"
#include "../Model/Guild.h"

namespace Gs2::Guild::Result
{
    class GS2GUILD_API FAcceptRequestByGuildNameResult final : public TSharedFromThis<FAcceptRequestByGuildNameResult>
    {
        TSharedPtr<Model::FReceiveMemberRequest> ItemValue;
        TSharedPtr<Model::FGuild> GuildValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FAcceptRequestByGuildNameResult();
        FAcceptRequestByGuildNameResult(
            const FAcceptRequestByGuildNameResult& From
        );
        ~FAcceptRequestByGuildNameResult() = default;

        TSharedPtr<FAcceptRequestByGuildNameResult> WithItem(const TSharedPtr<Model::FReceiveMemberRequest> Item);
        TSharedPtr<FAcceptRequestByGuildNameResult> WithGuild(const TSharedPtr<Model::FGuild> Guild);
        TSharedPtr<FAcceptRequestByGuildNameResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FReceiveMemberRequest> GetItem() const;
        TSharedPtr<Model::FGuild> GetGuild() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FAcceptRequestByGuildNameResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FAcceptRequestByGuildNameResult, ESPMode::ThreadSafe> FAcceptRequestByGuildNameResultPtr;
}