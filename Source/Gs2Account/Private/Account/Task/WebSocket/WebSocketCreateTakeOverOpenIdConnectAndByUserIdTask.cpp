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

#include "Account/Task/WebSocket/CreateTakeOverOpenIdConnectAndByUserIdTask.h"

#include "Containers/BackgroundableTicker.h"
#include "Core/Gs2Constant.h"
#include "Core/Net/WebSocket/Gs2WebSocketSession.h"
#include "Core/Net/WebSocket/Task/WebSocketResult.h"
#include "Account/Gs2AccountErrorResolver.h"

namespace Gs2::Account::Task::WebSocket
{
    FCreateTakeOverOpenIdConnectAndByUserIdTask::FCreateTakeOverOpenIdConnectAndByUserIdTask(
        const Core::Net::WebSocket::FGs2WebSocketSessionPtr Session,
        const Request::FCreateTakeOverOpenIdConnectAndByUserIdRequestPtr Request
    ): Session(Session), Request(Request)
    {
    }

    FCreateTakeOverOpenIdConnectAndByUserIdTask::FCreateTakeOverOpenIdConnectAndByUserIdTask(
        const FCreateTakeOverOpenIdConnectAndByUserIdTask& From
    ): TGs2Future(From), Session(From.Session), Request(From.Request)
    {
    }

    Core::Model::FGs2ErrorPtr FCreateTakeOverOpenIdConnectAndByUserIdTask::Action(
        const TSharedPtr<Result::FCreateTakeOverOpenIdConnectAndByUserIdResultPtr> Result
    )
    {
        if (this->Session->Credential()->ProjectToken().Len() == 0)
        {
            const auto Details = MakeShared<TArray<TSharedPtr<Core::Model::FGs2ErrorDetail>>>();
            return MakeShared<Core::Model::FSessionNotOpenError>(Details);
        }

        const auto RequestPayload = MakeShared<Core::Net::WebSocket::Task::FWebSocketSessionRequest>(Request->ToJson());
        RequestPayload->AddHeader(
            Session->Credential()->ClientId(),
            Session->Credential()->ProjectToken(),
            "account",
            "takeOver",
            "createTakeOverOpenIdConnectAndByUserId"
        );
        Session->Send(RequestPayload);

        UE_LOG(Gs2Log, VeryVerbose, TEXT("[%s:%s:%s] %s"), TEXT("account"), TEXT("takeOver"), TEXT("createTakeOverOpenIdConnectAndByUserId"), ToCStr(RequestPayload->Payload()));

        while (!Session->IsConnected() || !Session->IsComplete(RequestPayload->TaskId()))
        {
            // The engine ticker belongs to the game thread, which drives it while
            // another thread waits here.
            if (IsInGameThread())
            {
                FTSBackgroundableTicker::GetCoreTicker().Tick(0.01f);
            }
            FPlatformProcess::Sleep(0.01f);
        }

        const auto WebSocketResult = Session->GetResult(RequestPayload->TaskId());
        if (WebSocketResult->IsError())
        {
            return WebSocketResult->Error();
        }

        *Result = Result::FCreateTakeOverOpenIdConnectAndByUserIdResult::FromJson(WebSocketResult->Body());

        return nullptr;
    }

    void FCreateTakeOverOpenIdConnectAndByUserIdTask::OnError(Core::Model::FGs2ErrorPtr Error)
    {
        TGs2Future<Result::FCreateTakeOverOpenIdConnectAndByUserIdResult>::OnError(FGs2AccountErrorResolver::Resolve(TEXT("CreateTakeOverOpenIdConnectAndByUserId"), Error));
    }
}