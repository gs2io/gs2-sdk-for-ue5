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
#include "Exchange/Request/RestoreAwaitByUserIdRequest.h"
#include "Exchange/Result/RestoreAwaitByUserIdResult.h"

namespace Gs2::Exchange::Task::WebSocket
{
    class GS2EXCHANGE_API FRestoreAwaitByUserIdTask final : public Gs2::Core::Util::TGs2Future<Result::FRestoreAwaitByUserIdResult>
    {
        Core::Net::WebSocket::FGs2WebSocketSessionPtr Session;
        Request::FRestoreAwaitByUserIdRequestPtr Request;
    public:
        explicit FRestoreAwaitByUserIdTask(
            const Core::Net::WebSocket::FGs2WebSocketSessionPtr Session,
            const Request::FRestoreAwaitByUserIdRequestPtr Request
        );
        FRestoreAwaitByUserIdTask(
            const FRestoreAwaitByUserIdTask& From
        );
        virtual ~FRestoreAwaitByUserIdTask() override = default;

        virtual Core::Model::FGs2ErrorPtr Action(const TSharedPtr<Result::FRestoreAwaitByUserIdResultPtr> Result) override;
    };
    typedef TSharedPtr<FRestoreAwaitByUserIdTask, ESPMode::ThreadSafe> FRestoreAwaitByUserIdTaskPtr;
}