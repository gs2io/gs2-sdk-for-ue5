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

namespace Gs2::Log::Model
{
    class GS2LOG_API FResourceFlowPivot final : public FGs2Object, public TSharedFromThis<FResourceFlowPivot>
    {
        TOptional<FString> PivotTypeValue;
        TOptional<FString> KeyValue;
        TOptional<int64> UnitsValue;

    public:
        FResourceFlowPivot();
        FResourceFlowPivot(
            const FResourceFlowPivot& From
        );
        virtual ~FResourceFlowPivot() override = default;

        TSharedPtr<FResourceFlowPivot> WithPivotType(const TOptional<FString> PivotType);
        TSharedPtr<FResourceFlowPivot> WithKey(const TOptional<FString> Key);
        TSharedPtr<FResourceFlowPivot> WithUnits(const TOptional<int64> Units);

        TOptional<FString> GetPivotType() const;
        TOptional<FString> GetKey() const;
        TOptional<int64> GetUnits() const;
        FString GetUnitsString() const;


        static TSharedPtr<FResourceFlowPivot> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FResourceFlowPivot, ESPMode::ThreadSafe> FResourceFlowPivotPtr;
}