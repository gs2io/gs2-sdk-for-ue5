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
#include "../Model/ReceiveStatus.h"
#include "../Model/BonusModel.h"

namespace Gs2::LoginReward::Result
{
    class GS2LOGINREWARD_API FDeleteReceiveStatusByUserIdResult final : public TSharedFromThis<FDeleteReceiveStatusByUserIdResult>
    {
        TSharedPtr<Model::FReceiveStatus> ItemValue;
        TSharedPtr<Model::FBonusModel> BonusModelValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteReceiveStatusByUserIdResult();
        FDeleteReceiveStatusByUserIdResult(
            const FDeleteReceiveStatusByUserIdResult& From
        );
        ~FDeleteReceiveStatusByUserIdResult() = default;

        TSharedPtr<FDeleteReceiveStatusByUserIdResult> WithItem(const TSharedPtr<Model::FReceiveStatus> Item);
        TSharedPtr<FDeleteReceiveStatusByUserIdResult> WithBonusModel(const TSharedPtr<Model::FBonusModel> BonusModel);
        TSharedPtr<FDeleteReceiveStatusByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FReceiveStatus> GetItem() const;
        TSharedPtr<Model::FBonusModel> GetBonusModel() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteReceiveStatusByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteReceiveStatusByUserIdResult, ESPMode::ThreadSafe> FDeleteReceiveStatusByUserIdResultPtr;
}