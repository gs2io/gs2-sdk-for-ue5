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
#include "../Model/PostBan.h"

namespace Gs2::Chat::Result
{
    class GS2CHAT_API FAddPostBanByUserIdResult final : public TSharedFromThis<FAddPostBanByUserIdResult>
    {
        TSharedPtr<Model::FPostBan> ItemValue;
        
    public:
        
        FAddPostBanByUserIdResult();
        FAddPostBanByUserIdResult(
            const FAddPostBanByUserIdResult& From
        );
        ~FAddPostBanByUserIdResult() = default;

        TSharedPtr<FAddPostBanByUserIdResult> WithItem(const TSharedPtr<Model::FPostBan> Item);

        TSharedPtr<Model::FPostBan> GetItem() const;

        static TSharedPtr<FAddPostBanByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FAddPostBanByUserIdResult, ESPMode::ThreadSafe> FAddPostBanByUserIdResultPtr;
}