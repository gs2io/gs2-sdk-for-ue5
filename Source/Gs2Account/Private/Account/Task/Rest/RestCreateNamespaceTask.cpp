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

#include "Account/Task/Rest/CreateNamespaceTask.h"

#include "HttpManager.h"
#include "HttpModule.h"
#include "GenericPlatform/GenericPlatformHttp.h"
#include "Core/Gs2Constant.h"
#include "Core/Net/Rest/Gs2RestSession.h"
#include "Core/Net/Rest/RestResponseState.h"
#include "Interfaces/IHttpResponse.h"

namespace Gs2::Account::Task::Rest
{
    FCreateNamespaceTask::FCreateNamespaceTask(
        const Core::Net::Rest::FGs2RestSessionPtr Session,
        const Request::FCreateNamespaceRequestPtr Request
    ): Session(Session), Request(Request)
    {
    }

    FCreateNamespaceTask::FCreateNamespaceTask(
        const FCreateNamespaceTask& From
    ): TGs2Future(From), Session(From.Session), Request(From.Request)
    {
    }

    Core::Model::FGs2ErrorPtr FCreateNamespaceTask::Action(
        const TSharedPtr<Result::FCreateNamespaceResultPtr> Result
    )
    {

        if (this->Session->Credential()->ProjectToken().Len() == 0)
        {
            const auto Details = MakeShared<TArray<TSharedPtr<Core::Model::FGs2ErrorDetail>>>();
            return MakeShared<Core::Model::FSessionNotOpenError>(Details);
        }

        const auto Completion = MakeShared<Core::Net::Rest::FRestResponseState, ESPMode::ThreadSafe>();
        {
            const auto request = FHttpModule::Get().CreateRequest();
            request->OnProcessRequestComplete().BindLambda(
                [Completion](FHttpRequestPtr _, FHttpResponsePtr Response, bool Successful)
                {
                    if (Successful && Response.IsValid())
                    {
                        Completion->Complete(Response->GetResponseCode(), Response->GetContentAsString());
                    }
                    else
                    {
                        Completion->Complete(999, FString());
                    }
                }
            );
            auto Url = Core::FGs2Constant::EndpointHost
                .Replace(TEXT("{service}"), TEXT("account"))
                .Replace(TEXT("{region}"), *this->Session->RegionName())
                .Append("/");

            request->SetURL(Url);

            request->SetVerb(TEXT("POST"));

            FString Body;
            const TSharedRef<TJsonWriter<TCHAR>> Writer = TJsonWriterFactory<TCHAR>::Create(&Body);
            const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
            if (this->Request->GetName().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("name"), this->Request->GetName().GetValue());
            }
            if (this->Request->GetDescription().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("description"), this->Request->GetDescription().GetValue());
            }
            if (this->Request->GetTransactionSetting() != nullptr && this->Request->GetTransactionSetting().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("transactionSetting"), this->Request->GetTransactionSetting()->ToJson());
            }
            if (this->Request->GetTransactionSettingV2() != nullptr && this->Request->GetTransactionSettingV2().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("transactionSettingV2"), this->Request->GetTransactionSettingV2()->ToJson());
            }
            if (this->Request->GetChangePasswordIfTakeOver().IsSet())
            {
                JsonRootObject->SetBoolField(TEXT("changePasswordIfTakeOver"), this->Request->GetChangePasswordIfTakeOver().GetValue());
            }
            if (this->Request->GetDifferentUserIdForLoginAndDataRetention().IsSet())
            {
                JsonRootObject->SetBoolField(TEXT("differentUserIdForLoginAndDataRetention"), this->Request->GetDifferentUserIdForLoginAndDataRetention().GetValue());
            }
            if (this->Request->GetCreateAccountScript() != nullptr && this->Request->GetCreateAccountScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("createAccountScript"), this->Request->GetCreateAccountScript()->ToJson());
            }
            if (this->Request->GetAuthenticationScript() != nullptr && this->Request->GetAuthenticationScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("authenticationScript"), this->Request->GetAuthenticationScript()->ToJson());
            }
            if (this->Request->GetCreateTakeOverScript() != nullptr && this->Request->GetCreateTakeOverScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("createTakeOverScript"), this->Request->GetCreateTakeOverScript()->ToJson());
            }
            if (this->Request->GetDoTakeOverScript() != nullptr && this->Request->GetDoTakeOverScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("doTakeOverScript"), this->Request->GetDoTakeOverScript()->ToJson());
            }
            if (this->Request->GetBanScript() != nullptr && this->Request->GetBanScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("banScript"), this->Request->GetBanScript()->ToJson());
            }
            if (this->Request->GetUnBanScript() != nullptr && this->Request->GetUnBanScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("unBanScript"), this->Request->GetUnBanScript()->ToJson());
            }
            if (this->Request->GetAccountDeletionSetting() != nullptr && this->Request->GetAccountDeletionSetting().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("accountDeletionSetting"), this->Request->GetAccountDeletionSetting()->ToJson());
            }
            if (this->Request->GetRequestDeletionScript() != nullptr && this->Request->GetRequestDeletionScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("requestDeletionScript"), this->Request->GetRequestDeletionScript()->ToJson());
            }
            if (this->Request->GetCancelDeletionScript() != nullptr && this->Request->GetCancelDeletionScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("cancelDeletionScript"), this->Request->GetCancelDeletionScript()->ToJson());
            }
            if (this->Request->GetExecuteDeletionScript() != nullptr && this->Request->GetExecuteDeletionScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("executeDeletionScript"), this->Request->GetExecuteDeletionScript()->ToJson());
            }
            if (this->Request->GetRevocationSetting() != nullptr && this->Request->GetRevocationSetting().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("revocationSetting"), this->Request->GetRevocationSetting()->ToJson());
            }
            if (this->Request->GetLogSetting() != nullptr && this->Request->GetLogSetting().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("logSetting"), this->Request->GetLogSetting()->ToJson());
            }
            if (this->Request->GetContextStack().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("contextStack"), this->Request->GetContextStack().GetValue());
            }
            FJsonSerializer::Serialize(JsonRootObject.ToSharedRef(), Writer);
            request->SetContentAsString(Body);

            request->SetHeader("X-GS2-CLIENT-ID", this->Session->Credential()->ClientId());
            request->SetHeader("Authorization", "Bearer " + this->Session->Credential()->ProjectToken());
            request->SetHeader("Content-Type", "application/json");

            request->ProcessRequest();
            UE_LOG(Gs2Log, VeryVerbose, TEXT("[%s] %s %s"), TEXT("POST"), ToCStr(Url), ToCStr(Body));
        }

        if (FPlatformTLS::GetCurrentThreadId() == GGameThreadId)
        {
            FHttpModule::Get().GetHttpManager().Flush(EHttpFlushReason::FullFlush);
        }
        else
        {
            while (!Completion->IsComplete())
            {
                FPlatformProcess::Sleep(0.01f);
            }
        }

        int32 ResponseCode = 999;
        FString ResponseBody;
        if (!Completion->TryGetResponse(ResponseCode, ResponseBody))
        {
            const auto Details = MakeShared<TArray<TSharedPtr<Core::Model::FGs2ErrorDetail>>>();
            return MakeShared<Core::Model::FUnknownError>(Details);
        }

        if (ResponseCode / 100 == 2)
        {
            UE_LOG(Gs2Log, Verbose, TEXT("[%d] %s"), ResponseCode, ToCStr(ResponseBody));

            TSharedPtr<FJsonObject> JsonRootObject;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(ResponseBody);
                FJsonSerializer::Deserialize(JsonReader, JsonRootObject))
            {
                auto Details = TArray<TSharedPtr<Core::Model::FGs2ErrorDetail>>();
                *Result = Result::FCreateNamespaceResult::FromJson(JsonRootObject);
                return nullptr;
            }
            const auto Details = MakeShared<TArray<TSharedPtr<Core::Model::FGs2ErrorDetail>>>();
            return MakeShared<Core::Model::FUnknownError>(Details);
        }
        return Core::Model::FGs2Error::FromResponse(ResponseCode, ResponseBody);
    }
}