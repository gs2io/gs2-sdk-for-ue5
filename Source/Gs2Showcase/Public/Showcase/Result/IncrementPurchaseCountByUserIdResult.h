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
#include "../Model/RandomDisplayItem.h"
#include "../Model/AcquireAction.h"

namespace Gs2::Showcase::Result
{
    class GS2SHOWCASE_API FIncrementPurchaseCountByUserIdResult final : public TSharedFromThis<FIncrementPurchaseCountByUserIdResult>
    {
        TSharedPtr<Model::FRandomDisplayItem> ItemValue;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActionsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FIncrementPurchaseCountByUserIdResult();
        FIncrementPurchaseCountByUserIdResult(
            const FIncrementPurchaseCountByUserIdResult& From
        );
        ~FIncrementPurchaseCountByUserIdResult() = default;

        TSharedPtr<FIncrementPurchaseCountByUserIdResult> WithItem(const TSharedPtr<Model::FRandomDisplayItem> Item);
        TSharedPtr<FIncrementPurchaseCountByUserIdResult> WithRevertAcquireActions(const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions);
        TSharedPtr<FIncrementPurchaseCountByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FRandomDisplayItem> GetItem() const;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> GetRevertAcquireActions() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FIncrementPurchaseCountByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FIncrementPurchaseCountByUserIdResult, ESPMode::ThreadSafe> FIncrementPurchaseCountByUserIdResultPtr;
}