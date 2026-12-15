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
#include "../Model/Status.h"

namespace Gs2::Experience::Result
{
    class GS2EXPERIENCE_API FGetStatusWithSignatureByUserIdResult final : public TSharedFromThis<FGetStatusWithSignatureByUserIdResult>
    {
        TSharedPtr<Model::FStatus> ItemValue;
        TOptional<FString> BodyValue;
        TOptional<FString> SignatureValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetStatusWithSignatureByUserIdResult();
        FGetStatusWithSignatureByUserIdResult(
            const FGetStatusWithSignatureByUserIdResult& From
        );
        ~FGetStatusWithSignatureByUserIdResult() = default;

        TSharedPtr<FGetStatusWithSignatureByUserIdResult> WithItem(const TSharedPtr<Model::FStatus> Item);
        TSharedPtr<FGetStatusWithSignatureByUserIdResult> WithBody(const TOptional<FString> Body);
        TSharedPtr<FGetStatusWithSignatureByUserIdResult> WithSignature(const TOptional<FString> Signature);
        TSharedPtr<FGetStatusWithSignatureByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStatus> GetItem() const;
        TOptional<FString> GetBody() const;
        TOptional<FString> GetSignature() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetStatusWithSignatureByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetStatusWithSignatureByUserIdResult, ESPMode::ThreadSafe> FGetStatusWithSignatureByUserIdResultPtr;
}