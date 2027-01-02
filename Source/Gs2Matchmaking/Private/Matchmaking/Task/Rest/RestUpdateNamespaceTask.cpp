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

#include "Matchmaking/Task/Rest/UpdateNamespaceTask.h"

#include "HttpManager.h"
#include "HttpModule.h"
#include "GenericPlatform/GenericPlatformHttp.h"
#include "Core/Gs2Constant.h"
#include "Core/Net/Rest/Gs2RestSession.h"
#include "Core/Net/Rest/RestResponseState.h"
#include "Interfaces/IHttpResponse.h"

namespace Gs2::Matchmaking::Task::Rest
{
    FUpdateNamespaceTask::FUpdateNamespaceTask(
        const Core::Net::Rest::FGs2RestSessionPtr Session,
        const Request::FUpdateNamespaceRequestPtr Request
    ): Session(Session), Request(Request)
    {
    }

    FUpdateNamespaceTask::FUpdateNamespaceTask(
        const FUpdateNamespaceTask& From
    ): TGs2Future(From), Session(From.Session), Request(From.Request)
    {
    }

    Core::Model::FGs2ErrorPtr FUpdateNamespaceTask::Action(
        const TSharedPtr<Result::FUpdateNamespaceResultPtr> Result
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
                .Replace(TEXT("{service}"), TEXT("matchmaking"))
                .Replace(TEXT("{region}"), *this->Session->RegionName())
                .Append("/{namespaceName}");

            Url = Url.Replace(
                TEXT("{namespaceName}"),
                !this->Request->GetNamespaceName().IsSet() || this->Request->GetNamespaceName().GetValue().Len() == 0 ?
                    TEXT("null") : ToCStr(*this->Request->GetNamespaceName())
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
            if (this->Request->GetTransactionSetting() != nullptr && this->Request->GetTransactionSetting().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("transactionSetting"), this->Request->GetTransactionSetting()->ToJson());
            }
            if (this->Request->GetTransactionSettingV2() != nullptr && this->Request->GetTransactionSettingV2().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("transactionSettingV2"), this->Request->GetTransactionSettingV2()->ToJson());
            }
            if (this->Request->GetEnableRating().IsSet())
            {
                JsonRootObject->SetBoolField(TEXT("enableRating"), this->Request->GetEnableRating().GetValue());
            }
            if (this->Request->GetEnableDisconnectDetection().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("enableDisconnectDetection"), this->Request->GetEnableDisconnectDetection().GetValue());
            }
            if (this->Request->GetDisconnectDetectionTimeoutSeconds().IsSet())
            {
                JsonRootObject->SetNumberField(TEXT("disconnectDetectionTimeoutSeconds"), this->Request->GetDisconnectDetectionTimeoutSeconds().GetValue());
            }
            if (this->Request->GetCreateGatheringTriggerType().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("createGatheringTriggerType"), this->Request->GetCreateGatheringTriggerType().GetValue());
            }
            if (this->Request->GetCreateGatheringTriggerRealtimeNamespaceId().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("createGatheringTriggerRealtimeNamespaceId"), this->Request->GetCreateGatheringTriggerRealtimeNamespaceId().GetValue());
            }
            if (this->Request->GetCreateGatheringTriggerScriptId().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("createGatheringTriggerScriptId"), this->Request->GetCreateGatheringTriggerScriptId().GetValue());
            }
            if (this->Request->GetCompleteMatchmakingTriggerType().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("completeMatchmakingTriggerType"), this->Request->GetCompleteMatchmakingTriggerType().GetValue());
            }
            if (this->Request->GetCompleteMatchmakingTriggerRealtimeNamespaceId().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("completeMatchmakingTriggerRealtimeNamespaceId"), this->Request->GetCompleteMatchmakingTriggerRealtimeNamespaceId().GetValue());
            }
            if (this->Request->GetCompleteMatchmakingTriggerScriptId().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("completeMatchmakingTriggerScriptId"), this->Request->GetCompleteMatchmakingTriggerScriptId().GetValue());
            }
            if (this->Request->GetEnableCollaborateSeasonRating().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("enableCollaborateSeasonRating"), this->Request->GetEnableCollaborateSeasonRating().GetValue());
            }
            if (this->Request->GetCollaborateSeasonRatingNamespaceId().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("collaborateSeasonRatingNamespaceId"), this->Request->GetCollaborateSeasonRatingNamespaceId().GetValue());
            }
            if (this->Request->GetCollaborateSeasonRatingTtl().IsSet())
            {
                JsonRootObject->SetNumberField(TEXT("collaborateSeasonRatingTtl"), this->Request->GetCollaborateSeasonRatingTtl().GetValue());
            }
            if (this->Request->GetCollaborateSeasonRatingRestrictPlayers().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("collaborateSeasonRatingRestrictPlayers"), this->Request->GetCollaborateSeasonRatingRestrictPlayers().GetValue());
            }
            if (this->Request->GetEnableCollaborateChat().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("enableCollaborateChat"), this->Request->GetEnableCollaborateChat().GetValue());
            }
            if (this->Request->GetCollaborateChatNamespaceId().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("collaborateChatNamespaceId"), this->Request->GetCollaborateChatNamespaceId().GetValue());
            }
            if (this->Request->GetChangeRatingScript() != nullptr && this->Request->GetChangeRatingScript().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("changeRatingScript"), this->Request->GetChangeRatingScript()->ToJson());
            }
            if (this->Request->GetJoinNotification() != nullptr && this->Request->GetJoinNotification().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("joinNotification"), this->Request->GetJoinNotification()->ToJson());
            }
            if (this->Request->GetLeaveNotification() != nullptr && this->Request->GetLeaveNotification().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("leaveNotification"), this->Request->GetLeaveNotification()->ToJson());
            }
            if (this->Request->GetCompleteNotification() != nullptr && this->Request->GetCompleteNotification().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("completeNotification"), this->Request->GetCompleteNotification()->ToJson());
            }
            if (this->Request->GetChangeRatingNotification() != nullptr && this->Request->GetChangeRatingNotification().IsValid())
            {
                JsonRootObject->SetObjectField(TEXT("changeRatingNotification"), this->Request->GetChangeRatingNotification()->ToJson());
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
                *Result = Result::FUpdateNamespaceResult::FromJson(JsonRootObject);
                return nullptr;
            }
            const auto Details = MakeShared<TArray<TSharedPtr<Core::Model::FGs2ErrorDetail>>>();
            return MakeShared<Core::Model::FUnknownError>(Details);
        }
        return Core::Model::FGs2Error::FromResponse(ResponseCode, ResponseBody);
    }
}