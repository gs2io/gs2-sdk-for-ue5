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
#include "../Model/FriendRequest.h"

namespace Gs2::Friend::Result
{
    class GS2FRIEND_API FGetReceiveRequestByUserIdResult final : public TSharedFromThis<FGetReceiveRequestByUserIdResult>
    {
        TSharedPtr<Model::FFriendRequest> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetReceiveRequestByUserIdResult();
        FGetReceiveRequestByUserIdResult(
            const FGetReceiveRequestByUserIdResult& From
        );
        ~FGetReceiveRequestByUserIdResult() = default;

        TSharedPtr<FGetReceiveRequestByUserIdResult> WithItem(const TSharedPtr<Model::FFriendRequest> Item);
        TSharedPtr<FGetReceiveRequestByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FFriendRequest> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetReceiveRequestByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetReceiveRequestByUserIdResult, ESPMode::ThreadSafe> FGetReceiveRequestByUserIdResultPtr;
}