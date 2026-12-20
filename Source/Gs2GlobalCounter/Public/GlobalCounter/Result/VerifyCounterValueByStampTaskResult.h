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
#include "../Model/Counter.h"

namespace Gs2::GlobalCounter::Result
{
    class GS2GLOBALCOUNTER_API FVerifyCounterValueByStampTaskResult final : public TSharedFromThis<FVerifyCounterValueByStampTaskResult>
    {
        TSharedPtr<Model::FCounter> ItemValue;
        TOptional<FString> NewContextStackValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FVerifyCounterValueByStampTaskResult();
        FVerifyCounterValueByStampTaskResult(
            const FVerifyCounterValueByStampTaskResult& From
        );
        ~FVerifyCounterValueByStampTaskResult() = default;

        TSharedPtr<FVerifyCounterValueByStampTaskResult> WithItem(const TSharedPtr<Model::FCounter> Item);
        TSharedPtr<FVerifyCounterValueByStampTaskResult> WithNewContextStack(const TOptional<FString> NewContextStack);
        TSharedPtr<FVerifyCounterValueByStampTaskResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FCounter> GetItem() const;
        TOptional<FString> GetNewContextStack() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FVerifyCounterValueByStampTaskResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FVerifyCounterValueByStampTaskResult, ESPMode::ThreadSafe> FVerifyCounterValueByStampTaskResultPtr;
}