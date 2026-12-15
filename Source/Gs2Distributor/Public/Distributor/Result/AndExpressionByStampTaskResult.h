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
    class GS2DISTRIBUTOR_API FAndExpressionByStampTaskResult final : public TSharedFromThis<FAndExpressionByStampTaskResult>
    {
        TOptional<FString> NewContextStackValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FAndExpressionByStampTaskResult();
        FAndExpressionByStampTaskResult(
            const FAndExpressionByStampTaskResult& From
        );
        ~FAndExpressionByStampTaskResult() = default;

        TSharedPtr<FAndExpressionByStampTaskResult> WithNewContextStack(const TOptional<FString> NewContextStack);
        TSharedPtr<FAndExpressionByStampTaskResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TOptional<FString> GetNewContextStack() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FAndExpressionByStampTaskResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FAndExpressionByStampTaskResult, ESPMode::ThreadSafe> FAndExpressionByStampTaskResultPtr;
}