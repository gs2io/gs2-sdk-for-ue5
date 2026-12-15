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

namespace Gs2::Version::Result
{
    class GS2VERSION_API FCalculateSignatureResult final : public TSharedFromThis<FCalculateSignatureResult>
    {
        TOptional<FString> BodyValue;
        TOptional<FString> SignatureValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FCalculateSignatureResult();
        FCalculateSignatureResult(
            const FCalculateSignatureResult& From
        );
        ~FCalculateSignatureResult() = default;

        TSharedPtr<FCalculateSignatureResult> WithBody(const TOptional<FString> Body);
        TSharedPtr<FCalculateSignatureResult> WithSignature(const TOptional<FString> Signature);
        TSharedPtr<FCalculateSignatureResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TOptional<FString> GetBody() const;
        TOptional<FString> GetSignature() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FCalculateSignatureResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FCalculateSignatureResult, ESPMode::ThreadSafe> FCalculateSignatureResultPtr;
}