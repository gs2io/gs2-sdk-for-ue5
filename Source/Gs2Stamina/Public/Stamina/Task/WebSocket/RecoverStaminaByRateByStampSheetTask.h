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
#include "Stamina/Request/RecoverStaminaByRateByStampSheetRequest.h"
#include "Stamina/Result/RecoverStaminaByRateByStampSheetResult.h"

namespace Gs2::Stamina::Task::WebSocket
{
    class GS2STAMINA_API FRecoverStaminaByRateByStampSheetTask final : public Gs2::Core::Util::TGs2Future<Result::FRecoverStaminaByRateByStampSheetResult>
    {
        Core::Net::WebSocket::FGs2WebSocketSessionPtr Session;
        Request::FRecoverStaminaByRateByStampSheetRequestPtr Request;
    public:
        explicit FRecoverStaminaByRateByStampSheetTask(
            const Core::Net::WebSocket::FGs2WebSocketSessionPtr Session,
            const Request::FRecoverStaminaByRateByStampSheetRequestPtr Request
        );
        FRecoverStaminaByRateByStampSheetTask(
            const FRecoverStaminaByRateByStampSheetTask& From
        );
        virtual ~FRecoverStaminaByRateByStampSheetTask() override = default;

        virtual Core::Model::FGs2ErrorPtr Action(const TSharedPtr<Result::FRecoverStaminaByRateByStampSheetResultPtr> Result) override;
    };
    typedef TSharedPtr<FRecoverStaminaByRateByStampSheetTask, ESPMode::ThreadSafe> FRecoverStaminaByRateByStampSheetTaskPtr;
}