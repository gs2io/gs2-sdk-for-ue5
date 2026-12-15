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

namespace Gs2::Auth::Result
{
    class GS2AUTH_API FLoginBySignatureResult final : public TSharedFromThis<FLoginBySignatureResult>
    {
        TOptional<FString> TokenValue;
        TOptional<FString> UserIdValue;
        TOptional<int64> ExpireValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FLoginBySignatureResult();
        FLoginBySignatureResult(
            const FLoginBySignatureResult& From
        );
        ~FLoginBySignatureResult() = default;

        TSharedPtr<FLoginBySignatureResult> WithToken(const TOptional<FString> Token);
        TSharedPtr<FLoginBySignatureResult> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FLoginBySignatureResult> WithExpire(const TOptional<int64> Expire);
        TSharedPtr<FLoginBySignatureResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TOptional<FString> GetToken() const;
        TOptional<FString> GetUserId() const;
        TOptional<int64> GetExpire() const;
        FString GetExpireString() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FLoginBySignatureResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FLoginBySignatureResult, ESPMode::ThreadSafe> FLoginBySignatureResultPtr;
}