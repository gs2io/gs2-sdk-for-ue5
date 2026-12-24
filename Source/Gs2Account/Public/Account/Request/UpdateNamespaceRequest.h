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
#include "Dom/JsonObject.h"
#include "../Model/TransactionSetting.h"
#include "../Model/TransactionSettingV2.h"
#include "../Model/ScriptSetting.h"
#include "../Model/AccountDeletionSetting.h"
#include "../Model/RevocationSetting.h"
#include "../Model/LogSetting.h"

namespace Gs2::Account::Request
{
    class FUpdateNamespaceRequest;

    class GS2ACCOUNT_API FUpdateNamespaceRequest final : public TSharedFromThis<FUpdateNamespaceRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> DescriptionValue;
        TSharedPtr<Model::FTransactionSetting> TransactionSettingValue;
        TSharedPtr<Model::FTransactionSettingV2> TransactionSettingV2Value;
        TOptional<bool> ChangePasswordIfTakeOverValue;
        TSharedPtr<Model::FScriptSetting> CreateAccountScriptValue;
        TSharedPtr<Model::FScriptSetting> AuthenticationScriptValue;
        TSharedPtr<Model::FScriptSetting> CreateTakeOverScriptValue;
        TSharedPtr<Model::FScriptSetting> DoTakeOverScriptValue;
        TSharedPtr<Model::FScriptSetting> BanScriptValue;
        TSharedPtr<Model::FScriptSetting> UnBanScriptValue;
        TSharedPtr<Model::FAccountDeletionSetting> AccountDeletionSettingValue;
        TSharedPtr<Model::FScriptSetting> RequestDeletionScriptValue;
        TSharedPtr<Model::FScriptSetting> CancelDeletionScriptValue;
        TSharedPtr<Model::FScriptSetting> ExecuteDeletionScriptValue;
        TSharedPtr<Model::FRevocationSetting> RevocationSettingValue;
        TSharedPtr<Model::FLogSetting> LogSettingValue;
        
    public:
        
        FUpdateNamespaceRequest();
        FUpdateNamespaceRequest(
            const FUpdateNamespaceRequest& From
        );
        ~FUpdateNamespaceRequest() = default;

        TSharedPtr<FUpdateNamespaceRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FUpdateNamespaceRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FUpdateNamespaceRequest> WithDescription(const TOptional<FString> Description);
        TSharedPtr<FUpdateNamespaceRequest> WithTransactionSetting(const TSharedPtr<Model::FTransactionSetting> TransactionSetting);
        TSharedPtr<FUpdateNamespaceRequest> WithTransactionSettingV2(const TSharedPtr<Model::FTransactionSettingV2> TransactionSettingV2);
        TSharedPtr<FUpdateNamespaceRequest> WithChangePasswordIfTakeOver(const TOptional<bool> ChangePasswordIfTakeOver);
        TSharedPtr<FUpdateNamespaceRequest> WithCreateAccountScript(const TSharedPtr<Model::FScriptSetting> CreateAccountScript);
        TSharedPtr<FUpdateNamespaceRequest> WithAuthenticationScript(const TSharedPtr<Model::FScriptSetting> AuthenticationScript);
        TSharedPtr<FUpdateNamespaceRequest> WithCreateTakeOverScript(const TSharedPtr<Model::FScriptSetting> CreateTakeOverScript);
        TSharedPtr<FUpdateNamespaceRequest> WithDoTakeOverScript(const TSharedPtr<Model::FScriptSetting> DoTakeOverScript);
        TSharedPtr<FUpdateNamespaceRequest> WithBanScript(const TSharedPtr<Model::FScriptSetting> BanScript);
        TSharedPtr<FUpdateNamespaceRequest> WithUnBanScript(const TSharedPtr<Model::FScriptSetting> UnBanScript);
        TSharedPtr<FUpdateNamespaceRequest> WithAccountDeletionSetting(const TSharedPtr<Model::FAccountDeletionSetting> AccountDeletionSetting);
        TSharedPtr<FUpdateNamespaceRequest> WithRequestDeletionScript(const TSharedPtr<Model::FScriptSetting> RequestDeletionScript);
        TSharedPtr<FUpdateNamespaceRequest> WithCancelDeletionScript(const TSharedPtr<Model::FScriptSetting> CancelDeletionScript);
        TSharedPtr<FUpdateNamespaceRequest> WithExecuteDeletionScript(const TSharedPtr<Model::FScriptSetting> ExecuteDeletionScript);
        TSharedPtr<FUpdateNamespaceRequest> WithRevocationSetting(const TSharedPtr<Model::FRevocationSetting> RevocationSetting);
        TSharedPtr<FUpdateNamespaceRequest> WithLogSetting(const TSharedPtr<Model::FLogSetting> LogSetting);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetDescription() const;
        TSharedPtr<Model::FTransactionSetting> GetTransactionSetting() const;
        TSharedPtr<Model::FTransactionSettingV2> GetTransactionSettingV2() const;
        TOptional<bool> GetChangePasswordIfTakeOver() const;
        FString GetChangePasswordIfTakeOverString() const;
        TSharedPtr<Model::FScriptSetting> GetCreateAccountScript() const;
        TSharedPtr<Model::FScriptSetting> GetAuthenticationScript() const;
        TSharedPtr<Model::FScriptSetting> GetCreateTakeOverScript() const;
        TSharedPtr<Model::FScriptSetting> GetDoTakeOverScript() const;
        TSharedPtr<Model::FScriptSetting> GetBanScript() const;
        TSharedPtr<Model::FScriptSetting> GetUnBanScript() const;
        TSharedPtr<Model::FAccountDeletionSetting> GetAccountDeletionSetting() const;
        TSharedPtr<Model::FScriptSetting> GetRequestDeletionScript() const;
        TSharedPtr<Model::FScriptSetting> GetCancelDeletionScript() const;
        TSharedPtr<Model::FScriptSetting> GetExecuteDeletionScript() const;
        TSharedPtr<Model::FRevocationSetting> GetRevocationSetting() const;
        TSharedPtr<Model::FLogSetting> GetLogSetting() const;

        static TSharedPtr<FUpdateNamespaceRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateNamespaceRequest> FUpdateNamespaceRequestPtr;
}