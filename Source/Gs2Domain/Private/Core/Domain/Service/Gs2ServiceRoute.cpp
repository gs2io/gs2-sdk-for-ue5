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

namespace Gs2::Core::Domain::Service
{
    const TArray<FGs2ServiceRoute>& Routes()
    {
        static const TArray<FGs2ServiceRoute> All = {
            AccountRoute(),
            AdRewardRoute(),
            AuthRoute(),
            BuffRoute(),
            ChatRoute(),
            DatastoreRoute(),
            DeployRoute(),
            DictionaryRoute(),
            DistributorRoute(),
            EnchantRoute(),
            EnhanceRoute(),
            ExchangeRoute(),
            ExperienceRoute(),
            FormationRoute(),
            FriendRoute(),
            FreezeRoute(),
            GuardRoute(),
            GatewayRoute(),
            GlobalCounterRoute(),
            GradeRoute(),
            GuildRoute(),
            IdentifierRoute(),
            IdleRoute(),
            InboxRoute(),
            InventoryRoute(),
            JobQueueRoute(),
            KeyRoute(),
            LimitRoute(),
            LogRoute(),
            LoginRewardRoute(),
            LockRoute(),
            LotteryRoute(),
            MatchmakingRoute(),
            MegaFieldRoute(),
            MissionRoute(),
            MoneyRoute(),
            Money2Route(),
            NewsRoute(),
            QuestRoute(),
            RankingRoute(),
            Ranking2Route(),
            RealtimeRoute(),
            ScheduleRoute(),
            ScriptRoute(),
            SeasonRatingRoute(),
            SerialKeyRoute(),
            ShowcaseRoute(),
            SkillTreeRoute(),
            StaminaRoute(),
            StateMachineRoute(),
            VersionRoute(),
        };
        return All;
    }
}
