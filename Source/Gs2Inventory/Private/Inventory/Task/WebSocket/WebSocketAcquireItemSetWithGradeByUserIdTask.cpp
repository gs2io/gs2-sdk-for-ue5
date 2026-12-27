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

#include "Inventory/Task/WebSocket/AcquireItemSetWithGradeByUserIdTask.h"

#include "Containers/BackgroundableTicker.h"
#include "Core/Gs2Constant.h"
#include "Core/Net/WebSocket/Gs2WebSocketSession.h"
#include "Core/Net/WebSocket/Task/WebSocketResult.h"
#include "Inventory/Gs2InventoryErrorResolver.h"

namespace Gs2::Inventory::Task::WebSocket
{
    FAcquireItemSetWithGradeByUserIdTask::FAcquireItemSetWithGradeByUserIdTask(
        const Core::Net::WebSocket::FGs2WebSocketSessionPtr Session,
        const Request::FAcquireItemSetWithGradeByUserIdRequestPtr Request
    ): Session(Session), Request(Request)
    {
    }

    FAcquireItemSetWithGradeByUserIdTask::FAcquireItemSetWithGradeByUserIdTask(
        const FAcquireItemSetWithGradeByUserIdTask& From
    ): TGs2Future(From), Session(From.Session), Request(From.Request)
    {
    }

    Core::Model::FGs2ErrorPtr FAcquireItemSetWithGradeByUserIdTask::Action(
        const TSharedPtr<Result::FAcquireItemSetWithGradeByUserIdResultPtr> Result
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
            "inventory",
            "itemSet",
            "acquireItemSetWithGradeByUserId"
        );
        Session->Send(RequestPayload);

        UE_LOG(Gs2Log, VeryVerbose, TEXT("[%s:%s:%s] %s"), TEXT("inventory"), TEXT("itemSet"), TEXT("acquireItemSetWithGradeByUserId"), ToCStr(RequestPayload->Payload()));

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

        *Result = Result::FAcquireItemSetWithGradeByUserIdResult::FromJson(WebSocketResult->Body());

        return nullptr;
    }

    void FAcquireItemSetWithGradeByUserIdTask::OnError(Core::Model::FGs2ErrorPtr Error)
    {
        TGs2Future<Result::FAcquireItemSetWithGradeByUserIdResult>::OnError(FGs2InventoryErrorResolver::Resolve(TEXT("AcquireItemSetWithGradeByUserId"), Error));
    }
}