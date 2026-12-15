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
#include "../Model/Trigger.h"

namespace Gs2::Schedule::Result
{
    class GS2SCHEDULE_API FVerifyTriggerByStampTaskResult final : public TSharedFromThis<FVerifyTriggerByStampTaskResult>
    {
        TSharedPtr<Model::FTrigger> ItemValue;
        TOptional<FString> NewContextStackValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FVerifyTriggerByStampTaskResult();
        FVerifyTriggerByStampTaskResult(
            const FVerifyTriggerByStampTaskResult& From
        );
        ~FVerifyTriggerByStampTaskResult() = default;

        TSharedPtr<FVerifyTriggerByStampTaskResult> WithItem(const TSharedPtr<Model::FTrigger> Item);
        TSharedPtr<FVerifyTriggerByStampTaskResult> WithNewContextStack(const TOptional<FString> NewContextStack);
        TSharedPtr<FVerifyTriggerByStampTaskResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FTrigger> GetItem() const;
        TOptional<FString> GetNewContextStack() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FVerifyTriggerByStampTaskResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FVerifyTriggerByStampTaskResult, ESPMode::ThreadSafe> FVerifyTriggerByStampTaskResultPtr;
}