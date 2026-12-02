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
#include "Experience/Request/GetLevelSyncByUserIdRequest.h"
#include "Experience/Result/GetLevelSyncByUserIdResult.h"

namespace Gs2::Experience::Task::WebSocket
{
    class GS2EXPERIENCE_API FGetLevelSyncByUserIdTask final : public Gs2::Core::Util::TGs2Future<Result::FGetLevelSyncByUserIdResult>
    {
        Core::Net::WebSocket::FGs2WebSocketSessionPtr Session;
        Request::FGetLevelSyncByUserIdRequestPtr Request;
    public:
        explicit FGetLevelSyncByUserIdTask(
            const Core::Net::WebSocket::FGs2WebSocketSessionPtr Session,
            const Request::FGetLevelSyncByUserIdRequestPtr Request
        );
        FGetLevelSyncByUserIdTask(
            const FGetLevelSyncByUserIdTask& From
        );
        virtual ~FGetLevelSyncByUserIdTask() override = default;

        virtual Core::Model::FGs2ErrorPtr Action(const TSharedPtr<Result::FGetLevelSyncByUserIdResultPtr> Result) override;
    };
    typedef TSharedPtr<FGetLevelSyncByUserIdTask, ESPMode::ThreadSafe> FGetLevelSyncByUserIdTaskPtr;
}