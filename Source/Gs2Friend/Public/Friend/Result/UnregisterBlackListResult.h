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
#include "../Model/BlackList.h"

namespace Gs2::Friend::Result
{
    class GS2FRIEND_API FUnregisterBlackListResult final : public TSharedFromThis<FUnregisterBlackListResult>
    {
        TSharedPtr<Model::FBlackList> ItemValue;
        TOptional<FString> NewContextStackValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FUnregisterBlackListResult();
        FUnregisterBlackListResult(
            const FUnregisterBlackListResult& From
        );
        ~FUnregisterBlackListResult() = default;

        TSharedPtr<FUnregisterBlackListResult> WithItem(const TSharedPtr<Model::FBlackList> Item);
        TSharedPtr<FUnregisterBlackListResult> WithNewContextStack(const TOptional<FString> NewContextStack);
        TSharedPtr<FUnregisterBlackListResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FBlackList> GetItem() const;
        TOptional<FString> GetNewContextStack() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FUnregisterBlackListResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUnregisterBlackListResult, ESPMode::ThreadSafe> FUnregisterBlackListResultPtr;
}