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


#include "Core/Domain/Model/TransactionConfiguration.h"
#include "Core/Model/Gs2ErrorResolver.h"

namespace Gs2::Core::Domain::Model
{
    FTransactionConfiguration::FTransactionConfiguration(
        const TOptional<FString> NamespaceName,
        const FStampTaskEvent StampTaskEventHandler,
        const FStampSheetEvent StampSheetEventHandler
    ):
        NamespaceName(NamespaceName.IsSet() ? NamespaceName : TOptional<FString>("default")),
        StampTaskEventHandler(StampTaskEventHandler),
        StampSheetEventHandler(StampSheetEventHandler),
        VerifyActionEventHandler(nullptr),
        ConsumeActionEventHandler(nullptr),
        AcquireActionEventHandler(nullptr)
    {
    }

    FTransactionConfiguration::FTransactionConfiguration(
        const TOptional<FString> NamespaceName,
        const FTransactionActionEvent VerifyActionEventHandler,
        const FTransactionActionEvent ConsumeActionEventHandler,
        const FTransactionActionEvent AcquireActionEventHandler
    ):
        NamespaceName(NamespaceName.IsSet() ? NamespaceName : TOptional<FString>("default")),
        StampTaskEventHandler(nullptr),
        StampSheetEventHandler(nullptr),
        VerifyActionEventHandler(VerifyActionEventHandler),
        ConsumeActionEventHandler(ConsumeActionEventHandler),
        AcquireActionEventHandler(AcquireActionEventHandler)
    {
    }
    
    FTransactionConfiguration::FTransactionConfiguration(
        const FTransactionConfiguration& From
    ):
        NamespaceName(From.NamespaceName),
        StampTaskEventHandler(From.StampTaskEventHandler),
        StampSheetEventHandler(From.StampSheetEventHandler),
        VerifyActionEventHandler(From.VerifyActionEventHandler),
        ConsumeActionEventHandler(From.ConsumeActionEventHandler),
        AcquireActionEventHandler(From.AcquireActionEventHandler)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FTransactionConfiguration::ApplyScriptTransactionResults(
        const Gs2::Core::Domain::FCacheDatabasePtr& Cache,
        const TSharedPtr<Gs2::Core::Model::FResultMetadata>& Metadata,
        const TOptional<int32> TimeOffset
    ) const
    {
        if (!Metadata.IsValid() || !Metadata->GetScriptTransactionResults().IsValid())
        {
            return nullptr;
        }
        const auto ToError = [](
            const TOptional<FString>& Action,
            const TOptional<int32>& StatusCode,
            const TOptional<FString>& Body
        ) -> Gs2::Core::Model::FGs2ErrorPtr
        {
            if (StatusCode.IsSet() && *StatusCode / 100 == 2)
            {
                return nullptr;
            }
            return Gs2::Core::Model::FGs2ErrorResolver::ResolveAction(
                Action.Get(FString()),
                Gs2::Core::Model::FGs2Error::FromResponse(StatusCode.Get(999), Body.Get(FString()))
            );
        };
        const auto ScriptTransactionResults = Metadata->GetScriptTransactionResults();
        for (const auto& ScriptTransactionResult : *ScriptTransactionResults)
        {
            const auto Result = ScriptTransactionResult.IsValid() ? ScriptTransactionResult->GetTransactionResult() : nullptr;
            if (!Result.IsValid())
            {
                continue;
            }
            if (const auto VerifyResults = Result->GetVerifyResults(); VerifyResults.IsValid())
            {
                for (int32 Index = 0; Index < VerifyResults->Num(); ++Index)
                {
                    const auto Item = (*VerifyResults)[Index];
                    if (!Item.IsValid())
                    {
                        continue;
                    }
                    if (const auto Error = ToError(Item->GetAction(), Item->GetStatusCode(), Item->GetVerifyResult()); Error.IsValid())
                    {
                        // 検証が失敗しても、サーバーは検証した時点の状態を result に入れて返す。成功したときと同じくハンドラに渡す
                        if (Error->GetResult().IsSet() && VerifyActionEventHandler)
                        {
                            VerifyActionEventHandler(
                                Cache,
                                ScriptTransactionResult->GetTransactionId().Get(FString()) + FString::Printf(TEXT("[%d]"), Index),
                                TimeOffset,
                                Item->GetAction().Get(FString()),
                                Item->GetVerifyRequest().Get(FString()),
                                *Error->GetResult()
                            );
                        }
                        return Error;
                    }
                }
            }
            if (const auto ConsumeResults = Result->GetConsumeResults(); ConsumeResults.IsValid())
            {
                for (const auto& Item : *ConsumeResults)
                {
                    if (!Item.IsValid())
                    {
                        continue;
                    }
                    if (const auto Error = ToError(Item->GetAction(), Item->GetStatusCode(), Item->GetConsumeResult()); Error.IsValid())
                    {
                        return Error;
                    }
                }
            }
            if (const auto AcquireResults = Result->GetAcquireResults(); AcquireResults.IsValid())
            {
                for (const auto& Item : *AcquireResults)
                {
                    if (!Item.IsValid())
                    {
                        continue;
                    }
                    if (const auto Error = ToError(Item->GetAction(), Item->GetStatusCode(), Item->GetAcquireResult()); Error.IsValid())
                    {
                        return Error;
                    }
                }
            }
        }
        for (const auto& ScriptTransactionResult : *ScriptTransactionResults)
        {
            const auto Result = ScriptTransactionResult.IsValid() ? ScriptTransactionResult->GetTransactionResult() : nullptr;
            if (!Result.IsValid())
            {
                continue;
            }
            const auto TransactionId = ScriptTransactionResult->GetTransactionId().Get(FString());
            if (const auto VerifyResults = Result->GetVerifyResults(); VerifyResults.IsValid())
            {
                for (int32 Index = 0; Index < VerifyResults->Num(); ++Index)
                {
                    if (const auto Item = (*VerifyResults)[Index]; Item.IsValid() && VerifyActionEventHandler)
                    {
                        VerifyActionEventHandler(
                            Cache,
                            TransactionId + FString::Printf(TEXT("[%d]"), Index),
                            TimeOffset,
                            Item->GetAction().Get(FString()),
                            Item->GetVerifyRequest().Get(FString()),
                            Item->GetVerifyResult().Get(FString())
                        );
                    }
                }
            }
            if (const auto ConsumeResults = Result->GetConsumeResults(); ConsumeResults.IsValid())
            {
                for (int32 Index = 0; Index < ConsumeResults->Num(); ++Index)
                {
                    if (const auto Item = (*ConsumeResults)[Index]; Item.IsValid() && ConsumeActionEventHandler)
                    {
                        ConsumeActionEventHandler(
                            Cache,
                            TransactionId + FString::Printf(TEXT("[%d]"), Index),
                            TimeOffset,
                            Item->GetAction().Get(FString()),
                            Item->GetConsumeRequest().Get(FString()),
                            Item->GetConsumeResult().Get(FString())
                        );
                    }
                }
            }
            if (const auto AcquireResults = Result->GetAcquireResults(); AcquireResults.IsValid())
            {
                for (const auto& Item : *AcquireResults)
                {
                    if (Item.IsValid() && AcquireActionEventHandler)
                    {
                        AcquireActionEventHandler(
                            Cache,
                            TransactionId,
                            TimeOffset,
                            Item->GetAction().Get(FString()),
                            Item->GetAcquireRequest().Get(FString()),
                            Item->GetAcquireResult().Get(FString())
                        );
                    }
                }
            }
        }
        return nullptr;
    }
}