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
#include "../Model/BlackList.h"

namespace Gs2::Friend::Result
{
    class GS2FRIEND_API FUnregisterBlackListByUserIdResult final : public TSharedFromThis<FUnregisterBlackListByUserIdResult>
    {
        TSharedPtr<Model::FBlackList> ItemValue;
        TOptional<FString> NewContextStackValue;
        
    public:
        
        FUnregisterBlackListByUserIdResult();
        FUnregisterBlackListByUserIdResult(
            const FUnregisterBlackListByUserIdResult& From
        );
        ~FUnregisterBlackListByUserIdResult() = default;

        TSharedPtr<FUnregisterBlackListByUserIdResult> WithItem(const TSharedPtr<Model::FBlackList> Item);
        TSharedPtr<FUnregisterBlackListByUserIdResult> WithNewContextStack(const TOptional<FString> NewContextStack);

        TSharedPtr<Model::FBlackList> GetItem() const;
        TOptional<FString> GetNewContextStack() const;

        static TSharedPtr<FUnregisterBlackListByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUnregisterBlackListByUserIdResult, ESPMode::ThreadSafe> FUnregisterBlackListByUserIdResultPtr;
}