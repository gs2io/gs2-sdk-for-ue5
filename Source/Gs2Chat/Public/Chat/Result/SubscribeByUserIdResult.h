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
#include "../Model/Subscribe.h"

namespace Gs2::Chat::Result
{
    class GS2CHAT_API FSubscribeByUserIdResult final : public TSharedFromThis<FSubscribeByUserIdResult>
    {
        TSharedPtr<Model::FSubscribe> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FSubscribeByUserIdResult();
        FSubscribeByUserIdResult(
            const FSubscribeByUserIdResult& From
        );
        ~FSubscribeByUserIdResult() = default;

        TSharedPtr<FSubscribeByUserIdResult> WithItem(const TSharedPtr<Model::FSubscribe> Item);
        TSharedPtr<FSubscribeByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FSubscribe> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FSubscribeByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSubscribeByUserIdResult, ESPMode::ThreadSafe> FSubscribeByUserIdResultPtr;
}