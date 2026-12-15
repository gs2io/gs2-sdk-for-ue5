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
#include "../Model/Wallet.h"
#include "../Model/AcquireAction.h"

namespace Gs2::Money::Result
{
    class GS2MONEY_API FWithdrawByUserIdResult final : public TSharedFromThis<FWithdrawByUserIdResult>
    {
        TSharedPtr<Model::FWallet> ItemValue;
        TOptional<float> PriceValue;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActionsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FWithdrawByUserIdResult();
        FWithdrawByUserIdResult(
            const FWithdrawByUserIdResult& From
        );
        ~FWithdrawByUserIdResult() = default;

        TSharedPtr<FWithdrawByUserIdResult> WithItem(const TSharedPtr<Model::FWallet> Item);
        TSharedPtr<FWithdrawByUserIdResult> WithPrice(const TOptional<float> Price);
        TSharedPtr<FWithdrawByUserIdResult> WithRevertAcquireActions(const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RevertAcquireActions);
        TSharedPtr<FWithdrawByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FWallet> GetItem() const;
        TOptional<float> GetPrice() const;
        FString GetPriceString() const;
        TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> GetRevertAcquireActions() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FWithdrawByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FWithdrawByUserIdResult, ESPMode::ThreadSafe> FWithdrawByUserIdResultPtr;
}