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

namespace Gs2::StateMachine::Request
{
    class FUpdateNamespaceRequest;

    class GS2STATEMACHINE_API FUpdateNamespaceRequest final : public TSharedFromThis<FUpdateNamespaceRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> DescriptionValue;
        TOptional<FString> SupportSpeculativeExecutionValue;
        TSharedPtr<Model::FTransactionSetting> TransactionSettingValue;
        TSharedPtr<Model::FTransactionSettingV2> TransactionSettingV2Value;
        TSharedPtr<Model::FScriptSetting> StartScriptValue;
        TSharedPtr<Model::FScriptSetting> PassScriptValue;
        TSharedPtr<Model::FScriptSetting> ErrorScriptValue;
        TOptional<int64> LowestStateMachineVersionValue;
        TOptional<bool> AllowDeleteStatusValue;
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
        TSharedPtr<FUpdateNamespaceRequest> WithSupportSpeculativeExecution(const TOptional<FString> SupportSpeculativeExecution);
        TSharedPtr<FUpdateNamespaceRequest> WithTransactionSetting(const TSharedPtr<Model::FTransactionSetting> TransactionSetting);
        TSharedPtr<FUpdateNamespaceRequest> WithTransactionSettingV2(const TSharedPtr<Model::FTransactionSettingV2> TransactionSettingV2);
        TSharedPtr<FUpdateNamespaceRequest> WithStartScript(const TSharedPtr<Model::FScriptSetting> StartScript);
        TSharedPtr<FUpdateNamespaceRequest> WithPassScript(const TSharedPtr<Model::FScriptSetting> PassScript);
        TSharedPtr<FUpdateNamespaceRequest> WithErrorScript(const TSharedPtr<Model::FScriptSetting> ErrorScript);
        TSharedPtr<FUpdateNamespaceRequest> WithLowestStateMachineVersion(const TOptional<int64> LowestStateMachineVersion);
        TSharedPtr<FUpdateNamespaceRequest> WithAllowDeleteStatus(const TOptional<bool> AllowDeleteStatus);
        TSharedPtr<FUpdateNamespaceRequest> WithLogSetting(const TSharedPtr<Model::FLogSetting> LogSetting);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetDescription() const;
        TOptional<FString> GetSupportSpeculativeExecution() const;
        TSharedPtr<Model::FTransactionSetting> GetTransactionSetting() const;
        TSharedPtr<Model::FTransactionSettingV2> GetTransactionSettingV2() const;
        TSharedPtr<Model::FScriptSetting> GetStartScript() const;
        TSharedPtr<Model::FScriptSetting> GetPassScript() const;
        TSharedPtr<Model::FScriptSetting> GetErrorScript() const;
        TOptional<int64> GetLowestStateMachineVersion() const;
        FString GetLowestStateMachineVersionString() const;
        TOptional<bool> GetAllowDeleteStatus() const;
        FString GetAllowDeleteStatusString() const;
        TSharedPtr<Model::FLogSetting> GetLogSetting() const;

        static TSharedPtr<FUpdateNamespaceRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdateNamespaceRequest> FUpdateNamespaceRequestPtr;
}