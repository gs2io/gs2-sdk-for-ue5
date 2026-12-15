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

namespace Gs2::Enchant::Result
{
    class GS2ENCHANT_API FPreUpdateCurrentParameterMasterResult final : public TSharedFromThis<FPreUpdateCurrentParameterMasterResult>
    {
        TOptional<FString> UploadTokenValue;
        TOptional<FString> UploadUrlValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FPreUpdateCurrentParameterMasterResult();
        FPreUpdateCurrentParameterMasterResult(
            const FPreUpdateCurrentParameterMasterResult& From
        );
        ~FPreUpdateCurrentParameterMasterResult() = default;

        TSharedPtr<FPreUpdateCurrentParameterMasterResult> WithUploadToken(const TOptional<FString> UploadToken);
        TSharedPtr<FPreUpdateCurrentParameterMasterResult> WithUploadUrl(const TOptional<FString> UploadUrl);
        TSharedPtr<FPreUpdateCurrentParameterMasterResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TOptional<FString> GetUploadToken() const;
        TOptional<FString> GetUploadUrl() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FPreUpdateCurrentParameterMasterResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FPreUpdateCurrentParameterMasterResult, ESPMode::ThreadSafe> FPreUpdateCurrentParameterMasterResultPtr;
}