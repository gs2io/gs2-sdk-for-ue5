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
#include "../Model/Message.h"

namespace Gs2::Inbox::Result
{
    class GS2INBOX_API FRestoreMessageByUserIdResult final : public TSharedFromThis<FRestoreMessageByUserIdResult>
    {
        TSharedPtr<Model::FMessage> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FRestoreMessageByUserIdResult();
        FRestoreMessageByUserIdResult(
            const FRestoreMessageByUserIdResult& From
        );
        ~FRestoreMessageByUserIdResult() = default;

        TSharedPtr<FRestoreMessageByUserIdResult> WithItem(const TSharedPtr<Model::FMessage> Item);
        TSharedPtr<FRestoreMessageByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FMessage> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FRestoreMessageByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FRestoreMessageByUserIdResult, ESPMode::ThreadSafe> FRestoreMessageByUserIdResultPtr;
}