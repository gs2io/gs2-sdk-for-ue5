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
    class GS2LOG_API FResourceFlowLink final : public FGs2Object, public TSharedFromThis<FResourceFlowLink>
    {
        TOptional<int32> SourceValue;
        TOptional<int32> TargetValue;
        TOptional<double> ValueValue;
        TOptional<int64> UnitsValue;
        TOptional<double> AmountValue;

    public:
        FResourceFlowLink();
        FResourceFlowLink(
            const FResourceFlowLink& From
        );
        virtual ~FResourceFlowLink() override = default;

        TSharedPtr<FResourceFlowLink> WithSource(const TOptional<int32> Source);
        TSharedPtr<FResourceFlowLink> WithTarget(const TOptional<int32> Target);
        TSharedPtr<FResourceFlowLink> WithValue(const TOptional<double> Value);
        TSharedPtr<FResourceFlowLink> WithUnits(const TOptional<int64> Units);
        TSharedPtr<FResourceFlowLink> WithAmount(const TOptional<double> Amount);

        TOptional<int32> GetSource() const;
        FString GetSourceString() const;
        TOptional<int32> GetTarget() const;
        FString GetTargetString() const;
        TOptional<double> GetValue() const;
        FString GetValueString() const;
        TOptional<int64> GetUnits() const;
        FString GetUnitsString() const;
        TOptional<double> GetAmount() const;
        FString GetAmountString() const;


        static TSharedPtr<FResourceFlowLink> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FResourceFlowLink, ESPMode::ThreadSafe> FResourceFlowLinkPtr;
}