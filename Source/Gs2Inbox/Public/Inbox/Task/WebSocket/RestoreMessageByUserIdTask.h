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

#include "Core/Gs2Core.h"
#include "Inbox/Request/RestoreMessageByUserIdRequest.h"
#include "Inbox/Result/RestoreMessageByUserIdResult.h"

namespace Gs2::Inbox::Task::WebSocket
{
    class GS2INBOX_API FRestoreMessageByUserIdTask final : public Gs2::Core::Util::TGs2Future<Result::FRestoreMessageByUserIdResult>
    {
        Core::Net::WebSocket::FGs2WebSocketSessionPtr Session;
        Request::FRestoreMessageByUserIdRequestPtr Request;
    public:
        explicit FRestoreMessageByUserIdTask(
            const Core::Net::WebSocket::FGs2WebSocketSessionPtr Session,
            const Request::FRestoreMessageByUserIdRequestPtr Request
        );
        FRestoreMessageByUserIdTask(
            const FRestoreMessageByUserIdTask& From
        );
        virtual ~FRestoreMessageByUserIdTask() override = default;

        virtual Core::Model::FGs2ErrorPtr Action(const TSharedPtr<Result::FRestoreMessageByUserIdResultPtr> Result) override;
    };
    typedef TSharedPtr<FRestoreMessageByUserIdTask, ESPMode::ThreadSafe> FRestoreMessageByUserIdTaskPtr;
}