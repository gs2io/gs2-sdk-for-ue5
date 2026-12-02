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
#include "Experience/Request/AddLevelSyncCapacityByUserIdRequest.h"
#include "Experience/Result/AddLevelSyncCapacityByUserIdResult.h"

namespace Gs2::Experience::Task::WebSocket
{
    class GS2EXPERIENCE_API FAddLevelSyncCapacityByUserIdTask final : public Gs2::Core::Util::TGs2Future<Result::FAddLevelSyncCapacityByUserIdResult>
    {
        Core::Net::WebSocket::FGs2WebSocketSessionPtr Session;
        Request::FAddLevelSyncCapacityByUserIdRequestPtr Request;
    public:
        explicit FAddLevelSyncCapacityByUserIdTask(
            const Core::Net::WebSocket::FGs2WebSocketSessionPtr Session,
            const Request::FAddLevelSyncCapacityByUserIdRequestPtr Request
        );
        FAddLevelSyncCapacityByUserIdTask(
            const FAddLevelSyncCapacityByUserIdTask& From
        );
        virtual ~FAddLevelSyncCapacityByUserIdTask() override = default;

        virtual Core::Model::FGs2ErrorPtr Action(const TSharedPtr<Result::FAddLevelSyncCapacityByUserIdResultPtr> Result) override;
    };
    typedef TSharedPtr<FAddLevelSyncCapacityByUserIdTask, ESPMode::ThreadSafe> FAddLevelSyncCapacityByUserIdTaskPtr;
}