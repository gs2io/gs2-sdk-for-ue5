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

#include "Inventory/Task/Rest/AcquireItemSetByUserIdTask.h"

#include "HttpManager.h"
#include "HttpModule.h"
#include "GenericPlatform/GenericPlatformHttp.h"
#include "Core/Gs2Constant.h"
#include "Core/Net/Rest/Gs2RestSession.h"
#include "Core/Net/Rest/RestResponseState.h"
#include "Inventory/Gs2InventoryErrorResolver.h"
#include "Interfaces/IHttpResponse.h"

namespace Gs2::Inventory::Task::Rest
{
    FAcquireItemSetByUserIdTask::FAcquireItemSetByUserIdTask(
        const Core::Net::Rest::FGs2RestSessionPtr Session,
        const Request::FAcquireItemSetByUserIdRequestPtr Request
    ): Session(Session), Request(Request)
    {
    }

    FAcquireItemSetByUserIdTask::FAcquireItemSetByUserIdTask(
        const FAcquireItemSetByUserIdTask& From
    ): TGs2Future(From), Session(From.Session), Request(From.Request)
    {
    }

    Core::Model::FGs2ErrorPtr FAcquireItemSetByUserIdTask::Action(
        const TSharedPtr<Result::FAcquireItemSetByUserIdResultPtr> Result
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
                .Replace(TEXT("{service}"), TEXT("inventory"))
                .Replace(TEXT("{region}"), *this->Session->RegionName())
                .Append("/{namespaceName}/user/{userId}/inventory/{inventoryName}/item/{itemName}/acquire");

            Url = Url.Replace(
                TEXT("{namespaceName}"),
                !this->Request->GetNamespaceName().IsSet() || this->Request->GetNamespaceName().GetValue().Len() == 0 ?
                    TEXT("null") : ToCStr(*this->Request->GetNamespaceName())
            );
            Url = Url.Replace(
                TEXT("{inventoryName}"),
                !this->Request->GetInventoryName().IsSet() || this->Request->GetInventoryName().GetValue().Len() == 0 ?
                    TEXT("null") : ToCStr(*this->Request->GetInventoryName())
            );
            Url = Url.Replace(
                TEXT("{itemName}"),
                !this->Request->GetItemName().IsSet() || this->Request->GetItemName().GetValue().Len() == 0 ?
                    TEXT("null") : ToCStr(*this->Request->GetItemName())
            );
            Url = Url.Replace(
                TEXT("{userId}"),
                !this->Request->GetUserId().IsSet() || this->Request->GetUserId().GetValue().Len() == 0 ?
                    TEXT("null") : ToCStr(*this->Request->GetUserId())
            );

            request->SetURL(Url);

            request->SetVerb(TEXT("POST"));

            FString Body;
            const TSharedRef<TJsonWriter<TCHAR>> Writer = TJsonWriterFactory<TCHAR>::Create(&Body);
            const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
            if (this->Request->GetAcquireCount().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("acquireCount"), FString::Printf(TEXT("%lld"), this->Request->GetAcquireCount().GetValue()));
            }
            if (this->Request->GetExpiresAt().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("expiresAt"), FString::Printf(TEXT("%lld"), this->Request->GetExpiresAt().GetValue()));
            }
            if (this->Request->GetCreateNewItemSet().IsSet())
            {
                JsonRootObject->SetBoolField(TEXT("createNewItemSet"), this->Request->GetCreateNewItemSet().GetValue());
            }
            if (this->Request->GetItemSetName().IsSet())
            {
                JsonRootObject->SetStringField(TEXT("itemSetName"), this->Request->GetItemSetName().GetValue());
            }
            if (this->Request->GetIgnoreBuff().IsSet())
            {
                JsonRootObject->SetBoolField(TEXT("ignoreBuff"), this->Request->GetIgnoreBuff().GetValue());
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
            if (this->Request->GetDuplicationAvoider().IsSet())
            {
                request->SetHeader("X-GS2-DUPLICATION-AVOIDER", this->Request->GetDuplicationAvoider().GetValue());
            }
            if (this->Request->GetTimeOffsetToken().IsSet())
            {
                request->SetHeader("X-GS2-TIME-OFFSET-TOKEN", this->Request->GetTimeOffsetToken().GetValue());
            }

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
                *Result = Result::FAcquireItemSetByUserIdResult::FromJson(JsonRootObject);
                return nullptr;
            }
            const auto Details = MakeShared<TArray<TSharedPtr<Core::Model::FGs2ErrorDetail>>>();
            return MakeShared<Core::Model::FUnknownError>(Details);
        }
        return Core::Model::FGs2Error::FromResponse(ResponseCode, ResponseBody);
    }

    void FAcquireItemSetByUserIdTask::OnError(Core::Model::FGs2ErrorPtr Error)
    {
        TGs2Future<Result::FAcquireItemSetByUserIdResult>::OnError(FGs2InventoryErrorResolver::Resolve(TEXT("AcquireItemSetByUserId"), Error));
    }
}