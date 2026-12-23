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

namespace Gs2::Deploy::Model
{
    class GS2DEPLOY_API FStackParameter final : public FGs2Object, public TSharedFromThis<FStackParameter>
    {
        TOptional<FString> NameValue;
        TOptional<FString> ValueValue;
        TOptional<bool> UsePreviousValueValue;

    public:
        FStackParameter();
        FStackParameter(
            const FStackParameter& From
        );
        virtual ~FStackParameter() override = default;

        TSharedPtr<FStackParameter> WithName(const TOptional<FString> Name);
        TSharedPtr<FStackParameter> WithValue(const TOptional<FString> Value);
        TSharedPtr<FStackParameter> WithUsePreviousValue(const TOptional<bool> UsePreviousValue);

        TOptional<FString> GetName() const;
        TOptional<FString> GetValue() const;
        TOptional<bool> GetUsePreviousValue() const;
        FString GetUsePreviousValueString() const;


        static TSharedPtr<FStackParameter> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FStackParameter, ESPMode::ThreadSafe> FStackParameterPtr;
}