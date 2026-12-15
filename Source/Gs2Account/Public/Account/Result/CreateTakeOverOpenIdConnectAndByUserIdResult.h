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
#include "../Model/TakeOver.h"

namespace Gs2::Account::Result
{
    class GS2ACCOUNT_API FCreateTakeOverOpenIdConnectAndByUserIdResult final : public TSharedFromThis<FCreateTakeOverOpenIdConnectAndByUserIdResult>
    {
        TSharedPtr<Model::FTakeOver> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FCreateTakeOverOpenIdConnectAndByUserIdResult();
        FCreateTakeOverOpenIdConnectAndByUserIdResult(
            const FCreateTakeOverOpenIdConnectAndByUserIdResult& From
        );
        ~FCreateTakeOverOpenIdConnectAndByUserIdResult() = default;

        TSharedPtr<FCreateTakeOverOpenIdConnectAndByUserIdResult> WithItem(const TSharedPtr<Model::FTakeOver> Item);
        TSharedPtr<FCreateTakeOverOpenIdConnectAndByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FTakeOver> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FCreateTakeOverOpenIdConnectAndByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FCreateTakeOverOpenIdConnectAndByUserIdResult, ESPMode::ThreadSafe> FCreateTakeOverOpenIdConnectAndByUserIdResultPtr;
}