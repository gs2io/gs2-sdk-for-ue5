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
#include "GlobalCounter/Request/ImportUserDataByUserIdRequest.h"
#include "GlobalCounter/Result/ImportUserDataByUserIdResult.h"

namespace Gs2::GlobalCounter::Task::WebSocket
{
    class GS2GLOBALCOUNTER_API FImportUserDataByUserIdTask final : public Gs2::Core::Util::TGs2Future<Result::FImportUserDataByUserIdResult>
    {
        Core::Net::WebSocket::FGs2WebSocketSessionPtr Session;
        Request::FImportUserDataByUserIdRequestPtr Request;
    public:
        explicit FImportUserDataByUserIdTask(
            const Core::Net::WebSocket::FGs2WebSocketSessionPtr Session,
            const Request::FImportUserDataByUserIdRequestPtr Request
        );
        FImportUserDataByUserIdTask(
            const FImportUserDataByUserIdTask& From
        );
        virtual ~FImportUserDataByUserIdTask() override = default;

        virtual Core::Model::FGs2ErrorPtr Action(const TSharedPtr<Result::FImportUserDataByUserIdResultPtr> Result) override;
    };
    typedef TSharedPtr<FImportUserDataByUserIdTask, ESPMode::ThreadSafe> FImportUserDataByUserIdTaskPtr;
}