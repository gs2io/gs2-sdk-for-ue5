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
#include "../Model/SimpleItem.h"

namespace Gs2::Inventory::Result
{
    class GS2INVENTORY_API FVerifySimpleItemByStampTaskResult final : public TSharedFromThis<FVerifySimpleItemByStampTaskResult>
    {
        TSharedPtr<Model::FSimpleItem> ItemValue;
        TOptional<FString> NewContextStackValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FVerifySimpleItemByStampTaskResult();
        FVerifySimpleItemByStampTaskResult(
            const FVerifySimpleItemByStampTaskResult& From
        );
        ~FVerifySimpleItemByStampTaskResult() = default;

        TSharedPtr<FVerifySimpleItemByStampTaskResult> WithItem(const TSharedPtr<Model::FSimpleItem> Item);
        TSharedPtr<FVerifySimpleItemByStampTaskResult> WithNewContextStack(const TOptional<FString> NewContextStack);
        TSharedPtr<FVerifySimpleItemByStampTaskResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FSimpleItem> GetItem() const;
        TOptional<FString> GetNewContextStack() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FVerifySimpleItemByStampTaskResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FVerifySimpleItemByStampTaskResult, ESPMode::ThreadSafe> FVerifySimpleItemByStampTaskResultPtr;
}