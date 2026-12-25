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

#include "Core/Gs2Domain.h"

// サービスのドメインのヘッダーを読むのは、サービスごとの EzGs2<Service>Factory.cpp だけにする。
// 全サービス分を 1 つの .cpp で読むと、コンパイルに何分もかかる。
namespace Gs2::UE5::Core::Domain::ServiceFactory
{
    Gs2::UE5::Account::Domain::FEzGs2AccountPtr CreateAccount(const Gs2::Account::Domain::FGs2AccountDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::AdReward::Domain::FEzGs2AdRewardPtr CreateAdReward(const Gs2::AdReward::Domain::FGs2AdRewardDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Auth::Domain::FEzGs2AuthPtr CreateAuth(const Gs2::Auth::Domain::FGs2AuthDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Buff::Domain::FEzGs2BuffPtr CreateBuff(const Gs2::Buff::Domain::FGs2BuffDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Chat::Domain::FEzGs2ChatPtr CreateChat(const Gs2::Chat::Domain::FGs2ChatDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Datastore::Domain::FEzGs2DatastorePtr CreateDatastore(const Gs2::Datastore::Domain::FGs2DatastoreDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Dictionary::Domain::FEzGs2DictionaryPtr CreateDictionary(const Gs2::Dictionary::Domain::FGs2DictionaryDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Distributor::Domain::FEzGs2DistributorPtr CreateDistributor(const Gs2::Distributor::Domain::FGs2DistributorDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Enchant::Domain::FEzGs2EnchantPtr CreateEnchant(const Gs2::Enchant::Domain::FGs2EnchantDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Enhance::Domain::FEzGs2EnhancePtr CreateEnhance(const Gs2::Enhance::Domain::FGs2EnhanceDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Exchange::Domain::FEzGs2ExchangePtr CreateExchange(const Gs2::Exchange::Domain::FGs2ExchangeDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Experience::Domain::FEzGs2ExperiencePtr CreateExperience(const Gs2::Experience::Domain::FGs2ExperienceDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Formation::Domain::FEzGs2FormationPtr CreateFormation(const Gs2::Formation::Domain::FGs2FormationDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Friend::Domain::FEzGs2FriendPtr CreateFriend(const Gs2::Friend::Domain::FGs2FriendDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Gateway::Domain::FEzGs2GatewayPtr CreateGateway(const Gs2::Gateway::Domain::FGs2GatewayDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::GlobalCounter::Domain::FEzGs2GlobalCounterPtr CreateGlobalCounter(const Gs2::GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Grade::Domain::FEzGs2GradePtr CreateGrade(const Gs2::Grade::Domain::FGs2GradeDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Guild::Domain::FEzGs2GuildPtr CreateGuild(const Gs2::Guild::Domain::FGs2GuildDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Inbox::Domain::FEzGs2InboxPtr CreateInbox(const Gs2::Inbox::Domain::FGs2InboxDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Idle::Domain::FEzGs2IdlePtr CreateIdle(const Gs2::Idle::Domain::FGs2IdleDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Inventory::Domain::FEzGs2InventoryPtr CreateInventory(const Gs2::Inventory::Domain::FGs2InventoryDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::JobQueue::Domain::FEzGs2JobQueuePtr CreateJobQueue(const Gs2::JobQueue::Domain::FGs2JobQueueDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Limit::Domain::FEzGs2LimitPtr CreateLimit(const Gs2::Limit::Domain::FGs2LimitDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::LoginReward::Domain::FEzGs2LoginRewardPtr CreateLoginReward(const Gs2::LoginReward::Domain::FGs2LoginRewardDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Lottery::Domain::FEzGs2LotteryPtr CreateLottery(const Gs2::Lottery::Domain::FGs2LotteryDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Matchmaking::Domain::FEzGs2MatchmakingPtr CreateMatchmaking(const Gs2::Matchmaking::Domain::FGs2MatchmakingDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::MegaField::Domain::FEzGs2MegaFieldPtr CreateMegaField(const Gs2::MegaField::Domain::FGs2MegaFieldDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Mission::Domain::FEzGs2MissionPtr CreateMission(const Gs2::Mission::Domain::FGs2MissionDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Money::Domain::FEzGs2MoneyPtr CreateMoney(const Gs2::Money::Domain::FGs2MoneyDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Money2::Domain::FEzGs2Money2Ptr CreateMoney2(const Gs2::Money2::Domain::FGs2Money2DomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::News::Domain::FEzGs2NewsPtr CreateNews(const Gs2::News::Domain::FGs2NewsDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Quest::Domain::FEzGs2QuestPtr CreateQuest(const Gs2::Quest::Domain::FGs2QuestDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Ranking::Domain::FEzGs2RankingPtr CreateRanking(const Gs2::Ranking::Domain::FGs2RankingDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Ranking2::Domain::FEzGs2Ranking2Ptr CreateRanking2(const Gs2::Ranking2::Domain::FGs2Ranking2DomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Realtime::Domain::FEzGs2RealtimePtr CreateRealtime(const Gs2::Realtime::Domain::FGs2RealtimeDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Schedule::Domain::FEzGs2SchedulePtr CreateSchedule(const Gs2::Schedule::Domain::FGs2ScheduleDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::SeasonRating::Domain::FEzGs2SeasonRatingPtr CreateSeasonRating(const Gs2::SeasonRating::Domain::FGs2SeasonRatingDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::SerialKey::Domain::FEzGs2SerialKeyPtr CreateSerialKey(const Gs2::SerialKey::Domain::FGs2SerialKeyDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Showcase::Domain::FEzGs2ShowcasePtr CreateShowcase(const Gs2::Showcase::Domain::FGs2ShowcaseDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::SkillTree::Domain::FEzGs2SkillTreePtr CreateSkillTree(const Gs2::SkillTree::Domain::FGs2SkillTreeDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Stamina::Domain::FEzGs2StaminaPtr CreateStamina(const Gs2::Stamina::Domain::FGs2StaminaDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::StateMachine::Domain::FEzGs2StateMachinePtr CreateStateMachine(const Gs2::StateMachine::Domain::FGs2StateMachineDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
    Gs2::UE5::Version::Domain::FEzGs2VersionPtr CreateVersion(const Gs2::Version::Domain::FGs2VersionDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection);
}
