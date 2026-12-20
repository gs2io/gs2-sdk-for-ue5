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

namespace Gs2::GlobalCounter::Result
{
    class GS2GLOBALCOUNTER_API FPrepareImportUserDataByUserIdResult final : public TSharedFromThis<FPrepareImportUserDataByUserIdResult>
    {
        TOptional<FString> UploadTokenValue;
        TOptional<FString> UploadUrlValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FPrepareImportUserDataByUserIdResult();
        FPrepareImportUserDataByUserIdResult(
            const FPrepareImportUserDataByUserIdResult& From
        );
        ~FPrepareImportUserDataByUserIdResult() = default;

        TSharedPtr<FPrepareImportUserDataByUserIdResult> WithUploadToken(const TOptional<FString> UploadToken);
        TSharedPtr<FPrepareImportUserDataByUserIdResult> WithUploadUrl(const TOptional<FString> UploadUrl);
        TSharedPtr<FPrepareImportUserDataByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TOptional<FString> GetUploadToken() const;
        TOptional<FString> GetUploadUrl() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FPrepareImportUserDataByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FPrepareImportUserDataByUserIdResult, ESPMode::ThreadSafe> FPrepareImportUserDataByUserIdResultPtr;
}