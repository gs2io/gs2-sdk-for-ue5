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
#include "../Model/Received.h"

namespace Gs2::Inbox::Result
{
    class GS2INBOX_API FDeleteReceivedByUserIdResult final : public TSharedFromThis<FDeleteReceivedByUserIdResult>
    {
        TSharedPtr<Model::FReceived> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteReceivedByUserIdResult();
        FDeleteReceivedByUserIdResult(
            const FDeleteReceivedByUserIdResult& From
        );
        ~FDeleteReceivedByUserIdResult() = default;

        TSharedPtr<FDeleteReceivedByUserIdResult> WithItem(const TSharedPtr<Model::FReceived> Item);
        TSharedPtr<FDeleteReceivedByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FReceived> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteReceivedByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteReceivedByUserIdResult, ESPMode::ThreadSafe> FDeleteReceivedByUserIdResultPtr;
}