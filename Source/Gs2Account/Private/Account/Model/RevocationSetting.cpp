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

#include "Account/Model/RevocationSetting.h"

namespace Gs2::Account::Model
{
    FRevocationSetting::FRevocationSetting():
        RevokeOnDeleteTakeOverValue(TOptional<bool>()),
        RevokeOnDeleteAccountValue(TOptional<bool>())
    {
    }

    FRevocationSetting::FRevocationSetting(
        const FRevocationSetting& From
    ):
        RevokeOnDeleteTakeOverValue(From.RevokeOnDeleteTakeOverValue),
        RevokeOnDeleteAccountValue(From.RevokeOnDeleteAccountValue)
    {
    }

    TSharedPtr<FRevocationSetting> FRevocationSetting::WithRevokeOnDeleteTakeOver(
        const TOptional<bool> RevokeOnDeleteTakeOver
    )
    {
        this->RevokeOnDeleteTakeOverValue = RevokeOnDeleteTakeOver;
        return SharedThis(this);
    }

    TSharedPtr<FRevocationSetting> FRevocationSetting::WithRevokeOnDeleteAccount(
        const TOptional<bool> RevokeOnDeleteAccount
    )
    {
        this->RevokeOnDeleteAccountValue = RevokeOnDeleteAccount;
        return SharedThis(this);
    }
    TOptional<bool> FRevocationSetting::GetRevokeOnDeleteTakeOver() const
    {
        return RevokeOnDeleteTakeOverValue;
    }

    FString FRevocationSetting::GetRevokeOnDeleteTakeOverString() const
    {
        if (!RevokeOnDeleteTakeOverValue.IsSet())
        {
            return FString("null");
        }
        return FString(RevokeOnDeleteTakeOverValue.GetValue() ? "true" : "false");
    }
    TOptional<bool> FRevocationSetting::GetRevokeOnDeleteAccount() const
    {
        return RevokeOnDeleteAccountValue;
    }

    FString FRevocationSetting::GetRevokeOnDeleteAccountString() const
    {
        if (!RevokeOnDeleteAccountValue.IsSet())
        {
            return FString("null");
        }
        return FString(RevokeOnDeleteAccountValue.GetValue() ? "true" : "false");
    }

    TSharedPtr<FRevocationSetting> FRevocationSetting::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FRevocationSetting>()
            ->WithRevokeOnDeleteTakeOver(Data->HasField(ANSI_TO_TCHAR("revokeOnDeleteTakeOver")) ? [Data]() -> TOptional<bool>
                {
                    bool v;
                    if (Data->TryGetBoolField(ANSI_TO_TCHAR("revokeOnDeleteTakeOver"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<bool>();
                }() : TOptional<bool>())
            ->WithRevokeOnDeleteAccount(Data->HasField(ANSI_TO_TCHAR("revokeOnDeleteAccount")) ? [Data]() -> TOptional<bool>
                {
                    bool v;
                    if (Data->TryGetBoolField(ANSI_TO_TCHAR("revokeOnDeleteAccount"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<bool>();
                }() : TOptional<bool>());
    }

    TSharedPtr<FJsonObject> FRevocationSetting::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (RevokeOnDeleteTakeOverValue.IsSet())
        {
            JsonRootObject->SetBoolField(TEXT("revokeOnDeleteTakeOver"), RevokeOnDeleteTakeOverValue.GetValue());
        }
        if (RevokeOnDeleteAccountValue.IsSet())
        {
            JsonRootObject->SetBoolField(TEXT("revokeOnDeleteAccount"), RevokeOnDeleteAccountValue.GetValue());
        }
        return JsonRootObject;
    }

    FString FRevocationSetting::TypeName = "RevocationSetting";
}