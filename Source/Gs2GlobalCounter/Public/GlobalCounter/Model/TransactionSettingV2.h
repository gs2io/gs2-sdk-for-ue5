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
#include "Core/Gs2Object.h"

namespace Gs2::GlobalCounter::Model
{
    class GS2GLOBALCOUNTER_API FTransactionSettingV2 final : public FGs2Object, public TSharedFromThis<FTransactionSettingV2>
    {
        TOptional<FString> DistributorNamespaceIdValue;
        TOptional<bool> EnableParallelExecutionValue;

    public:
        FTransactionSettingV2();
        FTransactionSettingV2(
            const FTransactionSettingV2& From
        );
        virtual ~FTransactionSettingV2() override = default;

        TSharedPtr<FTransactionSettingV2> WithDistributorNamespaceId(const TOptional<FString> DistributorNamespaceId);
        TSharedPtr<FTransactionSettingV2> WithEnableParallelExecution(const TOptional<bool> EnableParallelExecution);

        TOptional<FString> GetDistributorNamespaceId() const;
        TOptional<bool> GetEnableParallelExecution() const;
        FString GetEnableParallelExecutionString() const;


        static TSharedPtr<FTransactionSettingV2> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FTransactionSettingV2, ESPMode::ThreadSafe> FTransactionSettingV2Ptr;
}