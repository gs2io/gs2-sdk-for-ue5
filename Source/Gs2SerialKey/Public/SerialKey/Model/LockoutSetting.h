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

namespace Gs2::SerialKey::Model
{
    class GS2SERIALKEY_API FLockoutSetting final : public FGs2Object, public TSharedFromThis<FLockoutSetting>
    {
        TOptional<int32> MaxFailedAttemptsValue;
        TOptional<int32> CountingPeriodMinutesValue;
        TOptional<int32> LockoutMinutesValue;

    public:
        FLockoutSetting();
        FLockoutSetting(
            const FLockoutSetting& From
        );
        virtual ~FLockoutSetting() override = default;

        TSharedPtr<FLockoutSetting> WithMaxFailedAttempts(const TOptional<int32> MaxFailedAttempts);
        TSharedPtr<FLockoutSetting> WithCountingPeriodMinutes(const TOptional<int32> CountingPeriodMinutes);
        TSharedPtr<FLockoutSetting> WithLockoutMinutes(const TOptional<int32> LockoutMinutes);

        TOptional<int32> GetMaxFailedAttempts() const;
        FString GetMaxFailedAttemptsString() const;
        TOptional<int32> GetCountingPeriodMinutes() const;
        FString GetCountingPeriodMinutesString() const;
        TOptional<int32> GetLockoutMinutes() const;
        FString GetLockoutMinutesString() const;


        static TSharedPtr<FLockoutSetting> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FLockoutSetting, ESPMode::ThreadSafe> FLockoutSettingPtr;
}