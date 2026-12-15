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
#include "../Model/Point.h"

namespace Gs2::AdReward::Result
{
    class GS2ADREWARD_API FConsumePointByStampTaskResult final : public TSharedFromThis<FConsumePointByStampTaskResult>
    {
        TSharedPtr<Model::FPoint> ItemValue;
        TOptional<FString> NewContextStackValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FConsumePointByStampTaskResult();
        FConsumePointByStampTaskResult(
            const FConsumePointByStampTaskResult& From
        );
        ~FConsumePointByStampTaskResult() = default;

        TSharedPtr<FConsumePointByStampTaskResult> WithItem(const TSharedPtr<Model::FPoint> Item);
        TSharedPtr<FConsumePointByStampTaskResult> WithNewContextStack(const TOptional<FString> NewContextStack);
        TSharedPtr<FConsumePointByStampTaskResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FPoint> GetItem() const;
        TOptional<FString> GetNewContextStack() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FConsumePointByStampTaskResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FConsumePointByStampTaskResult, ESPMode::ThreadSafe> FConsumePointByStampTaskResultPtr;
}