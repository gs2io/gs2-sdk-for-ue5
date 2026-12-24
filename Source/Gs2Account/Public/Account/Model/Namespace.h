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
#include "TransactionSetting.h"
#include "TransactionSettingV2.h"
#include "ScriptSetting.h"
#include "AccountDeletionSetting.h"
#include "RevocationSetting.h"
#include "LogSetting.h"

namespace Gs2::Account::Model
{
    class GS2ACCOUNT_API FNamespace final : public FGs2Object, public TSharedFromThis<FNamespace>
    {
        TOptional<FString> NamespaceIdValue;
        TOptional<FString> NameValue;
        TOptional<FString> DescriptionValue;
        TSharedPtr<FTransactionSetting> TransactionSettingValue;
        TSharedPtr<FTransactionSettingV2> TransactionSettingV2Value;
        TOptional<bool> ChangePasswordIfTakeOverValue;
        TOptional<bool> DifferentUserIdForLoginAndDataRetentionValue;
        TSharedPtr<FScriptSetting> CreateAccountScriptValue;
        TSharedPtr<FScriptSetting> AuthenticationScriptValue;
        TSharedPtr<FScriptSetting> CreateTakeOverScriptValue;
        TSharedPtr<FScriptSetting> DoTakeOverScriptValue;
        TSharedPtr<FScriptSetting> BanScriptValue;
        TSharedPtr<FScriptSetting> UnBanScriptValue;
        TSharedPtr<FAccountDeletionSetting> AccountDeletionSettingValue;
        TSharedPtr<FScriptSetting> RequestDeletionScriptValue;
        TSharedPtr<FScriptSetting> CancelDeletionScriptValue;
        TSharedPtr<FScriptSetting> ExecuteDeletionScriptValue;
        TSharedPtr<FRevocationSetting> RevocationSettingValue;
        TSharedPtr<FLogSetting> LogSettingValue;
        TOptional<int64> CreatedAtValue;
        TOptional<int64> UpdatedAtValue;
        TOptional<int64> RevisionValue;

    public:
        FNamespace();
        FNamespace(
            const FNamespace& From
        );
        virtual ~FNamespace() override = default;

        TSharedPtr<FNamespace> WithNamespaceId(const TOptional<FString> NamespaceId);
        TSharedPtr<FNamespace> WithName(const TOptional<FString> Name);
        TSharedPtr<FNamespace> WithDescription(const TOptional<FString> Description);
        TSharedPtr<FNamespace> WithTransactionSetting(const TSharedPtr<FTransactionSetting> TransactionSetting);
        TSharedPtr<FNamespace> WithTransactionSettingV2(const TSharedPtr<FTransactionSettingV2> TransactionSettingV2);
        TSharedPtr<FNamespace> WithChangePasswordIfTakeOver(const TOptional<bool> ChangePasswordIfTakeOver);
        TSharedPtr<FNamespace> WithDifferentUserIdForLoginAndDataRetention(const TOptional<bool> DifferentUserIdForLoginAndDataRetention);
        TSharedPtr<FNamespace> WithCreateAccountScript(const TSharedPtr<FScriptSetting> CreateAccountScript);
        TSharedPtr<FNamespace> WithAuthenticationScript(const TSharedPtr<FScriptSetting> AuthenticationScript);
        TSharedPtr<FNamespace> WithCreateTakeOverScript(const TSharedPtr<FScriptSetting> CreateTakeOverScript);
        TSharedPtr<FNamespace> WithDoTakeOverScript(const TSharedPtr<FScriptSetting> DoTakeOverScript);
        TSharedPtr<FNamespace> WithBanScript(const TSharedPtr<FScriptSetting> BanScript);
        TSharedPtr<FNamespace> WithUnBanScript(const TSharedPtr<FScriptSetting> UnBanScript);
        TSharedPtr<FNamespace> WithAccountDeletionSetting(const TSharedPtr<FAccountDeletionSetting> AccountDeletionSetting);
        TSharedPtr<FNamespace> WithRequestDeletionScript(const TSharedPtr<FScriptSetting> RequestDeletionScript);
        TSharedPtr<FNamespace> WithCancelDeletionScript(const TSharedPtr<FScriptSetting> CancelDeletionScript);
        TSharedPtr<FNamespace> WithExecuteDeletionScript(const TSharedPtr<FScriptSetting> ExecuteDeletionScript);
        TSharedPtr<FNamespace> WithRevocationSetting(const TSharedPtr<FRevocationSetting> RevocationSetting);
        TSharedPtr<FNamespace> WithLogSetting(const TSharedPtr<FLogSetting> LogSetting);
        TSharedPtr<FNamespace> WithCreatedAt(const TOptional<int64> CreatedAt);
        TSharedPtr<FNamespace> WithUpdatedAt(const TOptional<int64> UpdatedAt);
        TSharedPtr<FNamespace> WithRevision(const TOptional<int64> Revision);

        TOptional<FString> GetNamespaceId() const;
        TOptional<FString> GetName() const;
        TOptional<FString> GetDescription() const;
        TSharedPtr<FTransactionSetting> GetTransactionSetting() const;
        TSharedPtr<FTransactionSettingV2> GetTransactionSettingV2() const;
        TOptional<bool> GetChangePasswordIfTakeOver() const;
        FString GetChangePasswordIfTakeOverString() const;
        TOptional<bool> GetDifferentUserIdForLoginAndDataRetention() const;
        FString GetDifferentUserIdForLoginAndDataRetentionString() const;
        TSharedPtr<FScriptSetting> GetCreateAccountScript() const;
        TSharedPtr<FScriptSetting> GetAuthenticationScript() const;
        TSharedPtr<FScriptSetting> GetCreateTakeOverScript() const;
        TSharedPtr<FScriptSetting> GetDoTakeOverScript() const;
        TSharedPtr<FScriptSetting> GetBanScript() const;
        TSharedPtr<FScriptSetting> GetUnBanScript() const;
        TSharedPtr<FAccountDeletionSetting> GetAccountDeletionSetting() const;
        TSharedPtr<FScriptSetting> GetRequestDeletionScript() const;
        TSharedPtr<FScriptSetting> GetCancelDeletionScript() const;
        TSharedPtr<FScriptSetting> GetExecuteDeletionScript() const;
        TSharedPtr<FRevocationSetting> GetRevocationSetting() const;
        TSharedPtr<FLogSetting> GetLogSetting() const;
        TOptional<int64> GetCreatedAt() const;
        FString GetCreatedAtString() const;
        TOptional<int64> GetUpdatedAt() const;
        FString GetUpdatedAtString() const;
        TOptional<int64> GetRevision() const;
        FString GetRevisionString() const;

        static TOptional<FString> GetRegionFromGrn(const FString Grn);
        static TOptional<FString> GetOwnerIdFromGrn(const FString Grn);
        static TOptional<FString> GetNamespaceNameFromGrn(const FString Grn);

        static TSharedPtr<FNamespace> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;

        static FString TypeName;
    };
    typedef TSharedPtr<FNamespace, ESPMode::ThreadSafe> FNamespacePtr;
}