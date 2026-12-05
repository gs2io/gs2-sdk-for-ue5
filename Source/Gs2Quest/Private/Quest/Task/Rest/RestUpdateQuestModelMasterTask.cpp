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

#include "Quest/Task/Rest/UpdateQuestModelMasterTask.h"

#include "HttpManager.h"
#include "HttpModule.h"
#include "GenericPlatform/GenericPlatformHttp.h"
#include "Core/Gs2Constant.h"
#include "Core/Net/Rest/Gs2RestSession.h"
#include "Core/Net/Rest/RestResponseState.h"
#include "Interfaces/IHttpResponse.h"

namespace Gs2::Quest::Task::Rest
{
    FUpdateQuestModelMasterTask::FUpdateQuestModelMasterTask(
        const Core::Net::Rest::FGs2RestSessionPtr Session,
        const Request::FUpdateQuestModelMasterRequestPtr Request
    ): Session(Session), Request(Request)
    {
    }

    FUpdateQuestModelMasterTask::FUpdateQuestModelMasterTask(
        const FUpdateQuestModelMasterTask& From
    ): TGs2Future(From), Session(From.Session), Request(From.Request)
    {
    }

    Core::Model::FGs2ErrorPtr FUpdateQuestModelMasterTask::Action(
        const TSharedPtr<Result::FUpdateQuestModelMasterResultPtr> Result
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
                .Replace(TEXT("{service}"), TEXT("quest"))
                .Replace(TEXT("{region}"), *this->Session->RegionName())
                .Append("/{namespaceName}/master/group/{questGroupName}/quest/{questName}");

            Url = Url.Replace(
                TEXT("{namespaceName}"),
                !this->Request->GetNamespaceName().IsSet() || this->Request->GetNamespaceName().GetValue().Len() == 0 ?
                    TEXT("null") : ToCStr(*this->Request->GetNamespaceName())
            );
            Url = Url.Replace(
                TEXT("{questGroupName}"),
                !this->Request->GetQuestGroupName().IsSet() || this->Request->GetQuestGroupName().GetValue().Len() == 0 ?
                    TEXT("null") : ToCStr(*this->Request->GetQuestGroupName())
            );
            Url = Url.Replace(
                TEXT("{questName}"),
                !this->Request->GetQuestName().IsSet() || this->Request->GetQuestName().GetValue().Len() == 0 ?
                    TEXT("null") : ToCStr(*this->Request->GetQuestName())
            );

            request->SetURL(Url);

            request->SetVerb(TEXT("PUT"));

            FString Body;
            const TSharedRef<TJsonWriter<TCHAR>> Writer = TJsonWriterFactory<TCHAR>::Create(&Body);
            const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
            if (this->Request->GetDescription().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("description"), this->Request->GetDescription().GetValue());
            }
            if (this->Request->GetMetadata().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("metadata"), this->Request->GetMetadata().GetValue());
            }
            if (this->Request->GetContents() != nullptr && this->Request->GetContents().IsValid())
            {
                TArray<TSharedPtr<FJsonValue>> v;
                for (auto JsonObjectValue : *this->Request->GetContents())
                {
                    v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
                }
                JsonRootObject->SetArrayField(TEXT("contents"), v);
            }
            if (this->Request->GetChallengePeriodEventId().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("challengePeriodEventId"), this->Request->GetChallengePeriodEventId().GetValue());
            }
            if (this->Request->GetFirstCompleteAcquireActions() != nullptr && this->Request->GetFirstCompleteAcquireActions().IsValid())
            {
                TArray<TSharedPtr<FJsonValue>> v;
                for (auto JsonObjectValue : *this->Request->GetFirstCompleteAcquireActions())
                {
                    v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
                }
                JsonRootObject->SetArrayField(TEXT("firstCompleteAcquireActions"), v);
            }
            if (this->Request->GetVerifyActions() != nullptr && this->Request->GetVerifyActions().IsValid())
            {
                TArray<TSharedPtr<FJsonValue>> v;
                for (auto JsonObjectValue : *this->Request->GetVerifyActions())
                {
                    v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
                }
                JsonRootObject->SetArrayField(TEXT("verifyActions"), v);
            }
            if (this->Request->GetConsumeActions() != nullptr && this->Request->GetConsumeActions().IsValid())
            {
                TArray<TSharedPtr<FJsonValue>> v;
                for (auto JsonObjectValue : *this->Request->GetConsumeActions())
                {
                    v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
                }
                JsonRootObject->SetArrayField(TEXT("consumeActions"), v);
            }
            if (this->Request->GetFailedAcquireActionsMode().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("failedAcquireActionsMode"), this->Request->GetFailedAcquireActionsMode().GetValue());
            }
            if (this->Request->GetFailedAcquireActions() != nullptr && this->Request->GetFailedAcquireActions().IsValid())
            {
                TArray<TSharedPtr<FJsonValue>> v;
                for (auto JsonObjectValue : *this->Request->GetFailedAcquireActions())
                {
                    v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
                }
                JsonRootObject->SetArrayField(TEXT("failedAcquireActions"), v);
            }
            if (this->Request->GetPremiseQuestNames() != nullptr && this->Request->GetPremiseQuestNames().IsValid())
            {
                TArray<TSharedPtr<FJsonValue>> v;
                for (auto JsonObjectValue : *this->Request->GetPremiseQuestNames())
                {
                    v.Add(MakeShared<FJsonValueString>(JsonObjectValue));
                }
                JsonRootObject->SetArrayField(TEXT("premiseQuestNames"), v);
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
            UE_LOG(Gs2Log, VeryVerbose, TEXT("[%s] %s %s"), TEXT("PUT"), ToCStr(Url), ToCStr(Body));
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
                *Result = Result::FUpdateQuestModelMasterResult::FromJson(JsonRootObject);
                return nullptr;
            }
            const auto Details = MakeShared<TArray<TSharedPtr<Core::Model::FGs2ErrorDetail>>>();
            return MakeShared<Core::Model::FUnknownError>(Details);
        }
        return Core::Model::FGs2Error::FromResponse(ResponseCode, ResponseBody);
    }
}