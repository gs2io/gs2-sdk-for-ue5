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

namespace Gs2::Distributor::Result
{
    class GS2DISTRIBUTOR_API FRunStampTaskWithoutNamespaceResult final : public TSharedFromThis<FRunStampTaskWithoutNamespaceResult>
    {
        TOptional<FString> ContextStackValue;
        TOptional<int32> StatusCodeValue;
        TOptional<FString> ResultValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FRunStampTaskWithoutNamespaceResult();
        FRunStampTaskWithoutNamespaceResult(
            const FRunStampTaskWithoutNamespaceResult& From
        );
        ~FRunStampTaskWithoutNamespaceResult() = default;

        TSharedPtr<FRunStampTaskWithoutNamespaceResult> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FRunStampTaskWithoutNamespaceResult> WithStatusCode(const TOptional<int32> StatusCode);
        TSharedPtr<FRunStampTaskWithoutNamespaceResult> WithResult(const TOptional<FString> Result);
        TSharedPtr<FRunStampTaskWithoutNamespaceResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TOptional<FString> GetContextStack() const;
        TOptional<int32> GetStatusCode() const;
        FString GetStatusCodeString() const;
        TOptional<FString> GetResult() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FRunStampTaskWithoutNamespaceResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FRunStampTaskWithoutNamespaceResult, ESPMode::ThreadSafe> FRunStampTaskWithoutNamespaceResultPtr;
}