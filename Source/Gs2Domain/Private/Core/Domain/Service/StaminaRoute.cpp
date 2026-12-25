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

#include "Core/Domain/Service/Gs2ServiceRoute.h"

#include "Stamina/Domain/Gs2Stamina.h"

namespace Gs2::Core::Domain::Service
{
    FGs2ServiceRoute StaminaRoute()
    {
        typedef TGs2ServiceRoute<Gs2::Stamina::Domain::FGs2StaminaDomain, &FGs2::Stamina> FRoute;
        FGs2ServiceRoute Route;
        Route.ActionName = TEXT("Gs2Stamina");
        Route.JobName = TEXT("stamina");
        Route.DataName = TEXT("stamina");
        Route.Initialize = &FRoute::Initialize;
        Route.OnIssueTransaction = &FRoute::OnIssueTransaction;
        Route.HandleNotification = &FRoute::HandleNotification;
        Route.UpdateCacheFromStampSheet = &FRoute::UpdateCacheFromStampSheet;
        Route.UpdateCacheFromStampTask = &FRoute::UpdateCacheFromStampTask;
        Route.UpdateCacheFromJobResult = &FRoute::UpdateCacheFromJobResult;
        Route.PutUserData = &FRoute::PutUserData;
        Route.SetListCached = &FRoute::SetListCached;
        Route.ReplaceMasterData = &FRoute::ReplaceMasterData;
        return Route;
    }
}
