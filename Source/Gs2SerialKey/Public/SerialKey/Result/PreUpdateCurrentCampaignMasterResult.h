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

namespace Gs2::SerialKey::Result
{
    class GS2SERIALKEY_API FPreUpdateCurrentCampaignMasterResult final : public TSharedFromThis<FPreUpdateCurrentCampaignMasterResult>
    {
        TOptional<FString> UploadTokenValue;
        TOptional<FString> UploadUrlValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FPreUpdateCurrentCampaignMasterResult();
        FPreUpdateCurrentCampaignMasterResult(
            const FPreUpdateCurrentCampaignMasterResult& From
        );
        ~FPreUpdateCurrentCampaignMasterResult() = default;

        TSharedPtr<FPreUpdateCurrentCampaignMasterResult> WithUploadToken(const TOptional<FString> UploadToken);
        TSharedPtr<FPreUpdateCurrentCampaignMasterResult> WithUploadUrl(const TOptional<FString> UploadUrl);
        TSharedPtr<FPreUpdateCurrentCampaignMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TOptional<FString> GetUploadToken() const;
        TOptional<FString> GetUploadUrl() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FPreUpdateCurrentCampaignMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FPreUpdateCurrentCampaignMasterResult, ESPMode::ThreadSafe> FPreUpdateCurrentCampaignMasterResultPtr;
}