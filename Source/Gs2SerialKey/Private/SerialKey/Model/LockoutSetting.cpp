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

#include "SerialKey/Model/LockoutSetting.h"

namespace Gs2::SerialKey::Model
{
    FLockoutSetting::FLockoutSetting():
        MaxFailedAttemptsValue(TOptional<int32>()),
        CountingPeriodMinutesValue(TOptional<int32>()),
        LockoutMinutesValue(TOptional<int32>())
    {
    }

    FLockoutSetting::FLockoutSetting(
        const FLockoutSetting& From
    ):
        MaxFailedAttemptsValue(From.MaxFailedAttemptsValue),
        CountingPeriodMinutesValue(From.CountingPeriodMinutesValue),
        LockoutMinutesValue(From.LockoutMinutesValue)
    {
    }

    TSharedPtr<FLockoutSetting> FLockoutSetting::WithMaxFailedAttempts(
        const TOptional<int32> MaxFailedAttempts
    )
    {
        this->MaxFailedAttemptsValue = MaxFailedAttempts;
        return SharedThis(this);
    }

    TSharedPtr<FLockoutSetting> FLockoutSetting::WithCountingPeriodMinutes(
        const TOptional<int32> CountingPeriodMinutes
    )
    {
        this->CountingPeriodMinutesValue = CountingPeriodMinutes;
        return SharedThis(this);
    }

    TSharedPtr<FLockoutSetting> FLockoutSetting::WithLockoutMinutes(
        const TOptional<int32> LockoutMinutes
    )
    {
        this->LockoutMinutesValue = LockoutMinutes;
        return SharedThis(this);
    }
    TOptional<int32> FLockoutSetting::GetMaxFailedAttempts() const
    {
        return MaxFailedAttemptsValue;
    }

    FString FLockoutSetting::GetMaxFailedAttemptsString() const
    {
        if (!MaxFailedAttemptsValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), MaxFailedAttemptsValue.GetValue());
    }
    TOptional<int32> FLockoutSetting::GetCountingPeriodMinutes() const
    {
        return CountingPeriodMinutesValue;
    }

    FString FLockoutSetting::GetCountingPeriodMinutesString() const
    {
        if (!CountingPeriodMinutesValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), CountingPeriodMinutesValue.GetValue());
    }
    TOptional<int32> FLockoutSetting::GetLockoutMinutes() const
    {
        return LockoutMinutesValue;
    }

    FString FLockoutSetting::GetLockoutMinutesString() const
    {
        if (!LockoutMinutesValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), LockoutMinutesValue.GetValue());
    }

    TSharedPtr<FLockoutSetting> FLockoutSetting::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FLockoutSetting>()
            ->WithMaxFailedAttempts(Data->HasField(ANSI_TO_TCHAR("maxFailedAttempts")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("maxFailedAttempts"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithCountingPeriodMinutes(Data->HasField(ANSI_TO_TCHAR("countingPeriodMinutes")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("countingPeriodMinutes"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithLockoutMinutes(Data->HasField(ANSI_TO_TCHAR("lockoutMinutes")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("lockoutMinutes"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>());
    }

    TSharedPtr<FJsonObject> FLockoutSetting::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (MaxFailedAttemptsValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("maxFailedAttempts"), MaxFailedAttemptsValue.GetValue());
        }
        if (CountingPeriodMinutesValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("countingPeriodMinutes"), CountingPeriodMinutesValue.GetValue());
        }
        if (LockoutMinutesValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("lockoutMinutes"), LockoutMinutesValue.GetValue());
        }
        return JsonRootObject;
    }

    FString FLockoutSetting::TypeName = "LockoutSetting";
}