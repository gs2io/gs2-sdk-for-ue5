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
#include "../Model/LogSetting.h"

namespace Gs2::Version::Request
{
    class FCreateNamespaceRequest;

    class GS2VERSION_API FCreateNamespaceRequest final : public TSharedFromThis<FCreateNamespaceRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NameValue;
        TOptional<FString> DescriptionValue;
        TSharedPtr<Model::FTransactionSetting> TransactionSettingValue;
        TSharedPtr<Model::FTransactionSettingV2> TransactionSettingV2Value;
        TOptional<FString> AssumeUserIdValue;
        TOptional<bool> EnforceOnAllRequestsValue;
        TOptional<FString> EnforcementExemptSecurityPolicyIdValue;
        TSharedPtr<Model::FScriptSetting> AcceptVersionScriptValue;
        TOptional<FString> CheckVersionTriggerScriptIdValue;
        TSharedPtr<Model::FLogSetting> LogSettingValue;
        
    public:
        
        FCreateNamespaceRequest();
        FCreateNamespaceRequest(
            const FCreateNamespaceRequest& From
        );
        ~FCreateNamespaceRequest() = default;

        TSharedPtr<FCreateNamespaceRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FCreateNamespaceRequest> WithName(const TOptional<FString> Name);
        TSharedPtr<FCreateNamespaceRequest> WithDescription(const TOptional<FString> Description);
        TSharedPtr<FCreateNamespaceRequest> WithTransactionSetting(const TSharedPtr<Model::FTransactionSetting> TransactionSetting);
        TSharedPtr<FCreateNamespaceRequest> WithTransactionSettingV2(const TSharedPtr<Model::FTransactionSettingV2> TransactionSettingV2);
        TSharedPtr<FCreateNamespaceRequest> WithAssumeUserId(const TOptional<FString> AssumeUserId);
        TSharedPtr<FCreateNamespaceRequest> WithEnforceOnAllRequests(const TOptional<bool> EnforceOnAllRequests);
        TSharedPtr<FCreateNamespaceRequest> WithEnforcementExemptSecurityPolicyId(const TOptional<FString> EnforcementExemptSecurityPolicyId);
        TSharedPtr<FCreateNamespaceRequest> WithAcceptVersionScript(const TSharedPtr<Model::FScriptSetting> AcceptVersionScript);
        TSharedPtr<FCreateNamespaceRequest> WithCheckVersionTriggerScriptId(const TOptional<FString> CheckVersionTriggerScriptId);
        TSharedPtr<FCreateNamespaceRequest> WithLogSetting(const TSharedPtr<Model::FLogSetting> LogSetting);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetName() const;
        TOptional<FString> GetDescription() const;
        TSharedPtr<Model::FTransactionSetting> GetTransactionSetting() const;
        TSharedPtr<Model::FTransactionSettingV2> GetTransactionSettingV2() const;
        TOptional<FString> GetAssumeUserId() const;
        TOptional<bool> GetEnforceOnAllRequests() const;
        FString GetEnforceOnAllRequestsString() const;
        TOptional<FString> GetEnforcementExemptSecurityPolicyId() const;
        TSharedPtr<Model::FScriptSetting> GetAcceptVersionScript() const;
        TOptional<FString> GetCheckVersionTriggerScriptId() const;
        TSharedPtr<Model::FLogSetting> GetLogSetting() const;

        static TSharedPtr<FCreateNamespaceRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequestPtr;
}