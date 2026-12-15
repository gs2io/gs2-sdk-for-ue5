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
#include "../Model/Account.h"
#include "../Model/BanStatus.h"

namespace Gs2::Account::Result
{
    class GS2ACCOUNT_API FPreviewTakeOverOpenIdConnectResult final : public TSharedFromThis<FPreviewTakeOverOpenIdConnectResult>
    {
        TSharedPtr<Model::FAccount> ItemValue;
        TSharedPtr<TArray<TSharedPtr<Model::FBanStatus>>> BanStatusesValue;
        TOptional<FString> TokenValue;
        TOptional<int64> ExpireValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FPreviewTakeOverOpenIdConnectResult();
        FPreviewTakeOverOpenIdConnectResult(
            const FPreviewTakeOverOpenIdConnectResult& From
        );
        ~FPreviewTakeOverOpenIdConnectResult() = default;

        TSharedPtr<FPreviewTakeOverOpenIdConnectResult> WithItem(const TSharedPtr<Model::FAccount> Item);
        TSharedPtr<FPreviewTakeOverOpenIdConnectResult> WithBanStatuses(const TSharedPtr<TArray<TSharedPtr<Model::FBanStatus>>> BanStatuses);
        TSharedPtr<FPreviewTakeOverOpenIdConnectResult> WithToken(const TOptional<FString> Token);
        TSharedPtr<FPreviewTakeOverOpenIdConnectResult> WithExpire(const TOptional<int64> Expire);
        TSharedPtr<FPreviewTakeOverOpenIdConnectResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FAccount> GetItem() const;
        TSharedPtr<TArray<TSharedPtr<Model::FBanStatus>>> GetBanStatuses() const;
        TOptional<FString> GetToken() const;
        TOptional<int64> GetExpire() const;
        FString GetExpireString() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FPreviewTakeOverOpenIdConnectResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FPreviewTakeOverOpenIdConnectResult, ESPMode::ThreadSafe> FPreviewTakeOverOpenIdConnectResultPtr;
}