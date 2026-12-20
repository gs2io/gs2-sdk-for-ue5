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

#include "Core/Domain/Gs2.h"

#include "Account/Domain/Gs2Account.h"
#include "AdReward/Domain/Gs2AdReward.h"
#include "Auth/Domain/Gs2Auth.h"
#include "Buff/Domain/Gs2Buff.h"
#include "Chat/Domain/Gs2Chat.h"
#include "Core/Gs2Constant.h"
#include "Core/Net/Rest/Task/RestCloseTask.h"
#include "Core/Net/WebSocket/Task/WebSocketCloseTask.h"
#include "Datastore/Domain/Gs2Datastore.h"
#include "Deploy/Domain/Gs2Deploy.h"
#include "Dictionary/Domain/Gs2Dictionary.h"
#include "Distributor/Domain/Gs2Distributor.h"
#include "Distributor/Gs2DistributorRestClient.h"
#include "Distributor/Model/UserDataEntry.h"
#include "Distributor/Request/DescribeUserDataRequest.h"
#include "Distributor/Result/DescribeUserDataResult.h"
#include "Enchant/Domain/Gs2Enchant.h"
#include "Enhance/Domain/Gs2Enhance.h"
#include "Exchange/Domain/Gs2Exchange.h"
#include "Experience/Domain/Gs2Experience.h"
#include "Formation/Domain/Gs2Formation.h"
#include "Friend/Domain/Gs2Friend.h"
#include "Freeze/Domain/Gs2Freeze.h"
#include "Gateway/Domain/Gs2Gateway.h"
#include "GlobalCounter/Domain/Gs2GlobalCounter.h"
#include "Grade/Domain/Gs2Grade.h"
#include "Guard/Domain/Gs2Guard.h"
#include "Guild/Domain/Gs2Guild.h"
#include "Identifier/Domain/Gs2Identifier.h"
#include "Idle/Domain/Gs2Idle.h"
#include "Inbox/Domain/Gs2Inbox.h"
#include "Inventory/Domain/Gs2Inventory.h"
#include "JobQueue/Domain/Gs2JobQueue.h"
#include "JobQueue/Domain/Model/JobAccessToken.h"
#include "JobQueue/Domain/Model/UserAccessToken.h"
#include "Key/Domain/Gs2Key.h"
#include "Limit/Domain/Gs2Limit.h"
#include "Lock/Domain/Gs2Lock.h"
#include "Log/Domain/Gs2Log.h"
#include "LoginReward/Domain/Gs2LoginReward.h"
#include "Lottery/Domain/Gs2Lottery.h"
#include "Matchmaking/Domain/Gs2Matchmaking.h"
#include "MegaField/Domain/Gs2MegaField.h"
#include "Mission/Domain/Gs2Mission.h"
#include "Money/Domain/Gs2Money.h"
#include "Money2/Domain/Gs2Money2.h"
#include "News/Domain/Gs2News.h"
#include "Quest/Domain/Gs2Quest.h"
#include "Ranking/Domain/Gs2Ranking.h"
#include "Ranking2/Domain/Gs2Ranking2.h"
#include "Realtime/Domain/Gs2Realtime.h"
#include "Schedule/Domain/Gs2Schedule.h"
#include "Script/Domain/Gs2Script.h"
#include "SeasonRating/Domain/Gs2SeasonRating.h"
#include "SerialKey/Domain/Gs2SerialKey.h"
#include "Showcase/Domain/Gs2Showcase.h"
#include "SkillTree/Domain/Gs2SkillTree.h"
#include "Stamina/Domain/Gs2Stamina.h"
#include "StateMachine/Domain/Gs2StateMachine.h"
#include "Version/Domain/Gs2Version.h"


namespace Gs2::Core::Domain
{
    bool FGs2::TryParseJobResultScriptName(
        const FString& ScriptName,
        FString& Service,
        FString& Method
    )
    {
        Service.Reset();
        Method.Reset();

        const FString Prefix = TEXT("execute_");
        if (!ScriptName.StartsWith(Prefix, ESearchCase::CaseSensitive))
        {
            return false;
        }

        const FString ActionName = ScriptName.Mid(Prefix.Len());
        static const TCHAR* MultiWordServices[] = {
            TEXT("state_machine"), TEXT("global_counter"), TEXT("season_rating"), TEXT("login_reward"),
            TEXT("skill_tree"), TEXT("serial_key"), TEXT("mega_field"),
            TEXT("job_queue"), TEXT("ad_reward")
        };
        for (const TCHAR* Candidate : MultiWordServices)
        {
            const FString ServicePrefix = FString(Candidate) + TEXT("_");
            if (ActionName.StartsWith(ServicePrefix, ESearchCase::CaseSensitive))
            {
                const FString ParsedMethod = ActionName.Mid(ServicePrefix.Len());
                if (ParsedMethod.IsEmpty())
                {
                    return false;
                }
                Service = Candidate;
                Method = ParsedMethod;
                return true;
            }
        }

        const int32 SeparatorIndex = ActionName.Find(TEXT("_"), ESearchCase::CaseSensitive, ESearchDir::FromStart);
        if (SeparatorIndex <= 0 || SeparatorIndex == ActionName.Len() - 1)
        {
            return false;
        }
        Service = ActionName.Left(SeparatorIndex);
        Method = ActionName.Mid(SeparatorIndex + 1);
        return true;
    }

    FGs2::FGs2(
        Gs2::Core::Net::Rest::FGs2RestSessionPtr RestSession,
        Gs2::Core::Net::WebSocket::FGs2WebSocketSessionPtr _WebSocketSession,
        TOptional<FString> DistributorNamespaceName
    ):
        Cache(MakeShared<Core::Domain::FCacheDatabase>()),
        JobQueueDomain(MakeShared<Core::Domain::Model::FJobQueueDomain>(
            [&](
                const Gs2::JobQueue::Model::FJobPtr& Job,
                const Gs2::JobQueue::Model::FJobResultBodyPtr& Result,
                const TOptional<int32> TimeOffset
            )
            {
                UE_LOG(Gs2Log, Verbose, TEXT("JobQueueResult [%s] %s"), ToCStr(*Job->GetName()), ToCStr(*Result->GetResult()));
                UpdateCacheFromJobResult(Job, Result, TimeOffset);
            }
        )),
        TransactionConfiguration(MakeShared<Core::Domain::Model::FTransactionConfiguration>(
            DistributorNamespaceName,
            [&](const Gs2::Core::Domain::FCacheDatabasePtr, const FString, const TOptional<int32> TimeOffset, const FString Action, const FString Request, const FString Result)
            {
                UE_LOG(Gs2Log, Verbose, TEXT("StampTaskResult [%s][%s] %s"), ToCStr(Action), ToCStr(Request), ToCStr(Result));
                UpdateCacheFromStampTask(Action, Request, Result, TimeOffset);
            },
            [&](const Gs2::Core::Domain::FCacheDatabasePtr, const FString, const TOptional<int32> TimeOffset, const FString Action, const FString Request, const FString Result)
            {
                UE_LOG(Gs2Log, Verbose, TEXT("ConsumeActionResult [%s][%s] %s"), ToCStr(Action), ToCStr(Request), ToCStr(Result));
                UpdateCacheFromStampTask(Action, Request, Result, TimeOffset);
            },
            [&](const Gs2::Core::Domain::FCacheDatabasePtr, const FString, const TOptional<int32> TimeOffset, const FString Action, const FString Request, const FString Result)
            {
                UE_LOG(Gs2Log, Verbose, TEXT("AcquireActionResult [%s][%s] %s"), ToCStr(Action), ToCStr(Request), ToCStr(Result));
                UpdateCacheFromStampSheet(Action, Request, Result, TimeOffset);
            }
        )),
        RestSession(RestSession),
        WebSocketSession(_WebSocketSession),
        DistributorNamespaceName(DistributorNamespaceName),
        DispatchAccessToken([this](const Gs2::Auth::Model::FAccessTokenPtr& AccessToken) -> Gs2::Core::Model::FGs2ErrorPtr
        {
            const auto Future = Dispatch(AccessToken);
            Future->StartSynchronousTask();
            if (Future->GetTask().IsError())
            {
                return Future->GetTask().Error();
            }
            Future->EnsureCompletion();
            return nullptr;
        }),
        Account(nullptr),
        AdReward(nullptr),
        Auth(nullptr),
        Buff(nullptr),
        Chat(nullptr),
        Datastore(nullptr),
        Deploy(nullptr),
        Dictionary(nullptr),
        Distributor(nullptr),
        Enchant(nullptr),
        Enhance(nullptr),
        Exchange(nullptr),
        Experience(nullptr),
        Formation(nullptr),
        Friend(nullptr),
        Freeze(nullptr),
        Guard(nullptr),
        Gateway(nullptr),
        GlobalCounter(nullptr),
        Grade(nullptr),
        Guild(nullptr),
        Identifier(nullptr),
        Idle(nullptr),
        Inbox(nullptr),
        Inventory(nullptr),
        JobQueue(nullptr),
        Key(nullptr),
        Limit(nullptr),
        Log(nullptr),
        LoginReward(nullptr),
        Lock(nullptr),
        Lottery(nullptr),
        Matchmaking(nullptr),
        MegaField(nullptr),
        Mission(nullptr),
        Money(nullptr),
        Money2(nullptr),
        News(nullptr),
        Quest(nullptr),
        Ranking(nullptr),
        Ranking2(nullptr),
        Realtime(nullptr),
        Schedule(nullptr),
        Script(nullptr),
        SeasonRating(nullptr),
        SerialKey(nullptr),
        Showcase(nullptr),
        SkillTree(nullptr),
        Stamina(nullptr),
        StateMachine(nullptr),
        Version(nullptr),
        DefaultContextStack(RestSession),
        Disposed(false)
    {
        if (WebSocketSession.IsValid())
        {
            NotificationHandle = WebSocketSession->OnNotification().AddLambda([this](Core::Domain::Model::FNotificationMessagePtr Message)
            {
                if (Disposed)
                {
                    UE_LOG(Gs2Log, Error, TEXT("[WebSocketSession::OnNotification] FGs2 already disposed"));
                    return;
                }
                if (WebSocketSession->Disposed)
                {
                    UE_LOG(Gs2Log, Error, TEXT("[WebSocketSession::OnNotification] FGs2WebSocketSession already disposed"));
                    return;
                }
                if (Message->GetSubject()->Contains(":") && Message->GetPayload().IsSet())
                {
                    auto Service = FString("");
                    auto Method = FString("");
                    Message->GetSubject()->Split(FString(":"), &Service, &Method);
                    if (Service == "Gs2Account")
                    {
                        Account->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2AdReward")
                    {
                        AdReward->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Auth")
                    {
                        Auth->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Buff")
                    {
                        Buff->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Chat")
                    {
                        Chat->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Datastore")
                    {
                        Datastore->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Dictionary")
                    {
                        Dictionary->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Distributor")
                    {
                        Distributor->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Enchant")
                    {
                        Enchant->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Enhance")
                    {
                        Enhance->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Exchange")
                    {
                        Exchange->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Experience")
                    {
                        Experience->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Formation")
                    {
                        Formation->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Friend")
                    {
                        Friend->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Gateway")
                    {
                        Gateway->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2GlobalCounter")
                    {
                        GlobalCounter->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Grade")
                    {
                        Grade->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Guild")
                    {
                        Guild->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Identifier")
                    {
                        Identifier->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Idle")
                    {
                        Idle->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Inbox")
                    {
                        Inbox->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Inventory")
                    {
                        Inventory->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2JobQueue")
                    {
                        JobQueue->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Key")
                    {
                        Key->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Limit")
                    {
                        Limit->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Log")
                    {
                        Log->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2LoginReward")
                    {
                        LoginReward->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Lock")
                    {
                        Lock->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Lottery")
                    {
                        Lottery->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Matchmaking")
                    {
                        Matchmaking->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2MegaField")
                    {
                        MegaField->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Mission")
                    {
                        Mission->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Money")
                    {
                        Money->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Money2")
                    {
                        Money2->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2News")
                    {
                        News->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Quest")
                    {
                        Quest->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Ranking")
                    {
                        Ranking->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Ranking2")
                    {
                        Ranking2->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Realtime")
                    {
                        Realtime->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Schedule")
                    {
                        Schedule->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Script")
                    {
                        Script->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2SeasonRating")
                    {
                        SeasonRating->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2SerialKey")
                    {
                        SerialKey->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Showcase")
                    {
                        Showcase->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2SkillTree")
                    {
                        SkillTree->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Stamina")
                    {
                        Stamina->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2StateMachine")
                    {
                        StateMachine->HandleNotification(Method, *Message->GetPayload());
                    }
                    if (Service == "Gs2Version")
                    {
                        Version->HandleNotification(Method, *Message->GetPayload());
                    }
                }
            });
        }
    }

    FGs2::FGs2(
        const FGs2& From
    ):
        Cache(From.Cache),
        JobQueueDomain(From.JobQueueDomain),
        TransactionConfiguration(From.TransactionConfiguration),
        RestSession(From.RestSession),
        WebSocketSession(From.WebSocketSession),
        DistributorNamespaceName(From.DistributorNamespaceName),
        DispatchAccessToken([this](const Gs2::Auth::Model::FAccessTokenPtr& AccessToken) -> Gs2::Core::Model::FGs2ErrorPtr
        {
            const auto Future = Dispatch(AccessToken);
            Future->StartSynchronousTask();
            if (Future->GetTask().IsError())
            {
                return Future->GetTask().Error();
            }
            Future->EnsureCompletion();
            return nullptr;
        }),
        Account(From.Account),
        AdReward(From.AdReward),
        Auth(From.Auth),
        Buff(From.Buff),
        Chat(From.Chat),
        Datastore(From.Datastore),
        Dictionary(From.Dictionary),
        Distributor(From.Distributor),
        Enchant(From.Enchant),
        Enhance(From.Enhance),
        Exchange(From.Exchange),
        Experience(From.Experience),
        Formation(From.Formation),
        Friend(From.Friend),
        Freeze(From.Freeze),
        Guard(From.Guard),
        Gateway(From.Gateway),
        GlobalCounter(From.GlobalCounter),
        Grade(From.Grade),
        Guild(From.Guild),
        Identifier(From.Identifier),
        Idle(From.Idle),
        Inbox(From.Inbox),
        Inventory(From.Inventory),
        JobQueue(From.JobQueue),
        Key(From.Key),
        Limit(From.Limit),
        Log(From.Log),
        LoginReward(From.LoginReward),
        Lock(From.Lock),
        Lottery(From.Lottery),
        Matchmaking(From.Matchmaking),
        MegaField(From.MegaField),
        Mission(From.Mission),
        Money(From.Money),
        Money2(From.Money2),
        News(From.News),
        Quest(From.Quest),
        Ranking(From.Ranking),
        Ranking2(From.Ranking2),
        Realtime(From.Realtime),
        Schedule(From.Schedule),
        Script(From.Script),
        SeasonRating(From.SeasonRating),
        SerialKey(From.SerialKey),
        Showcase(From.Showcase),
        SkillTree(From.SkillTree),
        Stamina(From.Stamina),
        StateMachine(From.StateMachine),
        Version(From.Version),
        // A copy starts without a default of its own, as before; it still falls back to the session's.
        DefaultContextStack(From.RestSession),
        Disposed(From.Disposed),
        NotificationHandle()
    {
    }

    FGs2::~FGs2()
    {
        Disposed = true;
        if (WebSocketSession.IsValid() && NotificationHandle.IsValid())
        {
            WebSocketSession->OnNotification().Remove(NotificationHandle);
        }
    }

    void FGs2::Initialize()
    {
        Account = MakeShared<Account::Domain::FGs2AccountDomain>(SharedThis(this));
        AdReward = MakeShared<AdReward::Domain::FGs2AdRewardDomain>(SharedThis(this));
        Auth = MakeShared<Auth::Domain::FGs2AuthDomain>(SharedThis(this));
        Buff = MakeShared<Buff::Domain::FGs2BuffDomain>(SharedThis(this));
        Chat = MakeShared<Chat::Domain::FGs2ChatDomain>(SharedThis(this));
        Datastore = MakeShared<Datastore::Domain::FGs2DatastoreDomain>(SharedThis(this));
        Deploy = MakeShared<Deploy::Domain::FGs2DeployDomain>(SharedThis(this));
        Dictionary = MakeShared<Dictionary::Domain::FGs2DictionaryDomain>(SharedThis(this));
        Distributor = MakeShared<Distributor::Domain::FGs2DistributorDomain>(SharedThis(this));
        Distributor->SetUserDataStore(
            [this](const FString& Service, const TOptional<FString>& NamespaceName, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset, const FString& Kind, const FString& Payload)
            {
                return PutUserData(Service, NamespaceName, UserId, TimeOffset, Kind, Payload);
            },
            [this](const FString& Service, const TOptional<int32>& TimeOffset, const FString& Kind, const FString& ParentKey)
            {
                return SetListCached(Service, TimeOffset, Kind, ParentKey);
            }
        );
        Distributor->SetMasterDataStore(
            [this](const FString& Service, const FString& NamespaceName, const Gs2::Core::Domain::FMasterDataEntries& Entries)
            {
                return ReplaceMasterData(Service, NamespaceName, Entries);
            }
        );
        Enchant = MakeShared<Enchant::Domain::FGs2EnchantDomain>(SharedThis(this));
        Enhance = MakeShared<Enhance::Domain::FGs2EnhanceDomain>(SharedThis(this));
        Exchange = MakeShared<Exchange::Domain::FGs2ExchangeDomain>(SharedThis(this));
        Experience = MakeShared<Experience::Domain::FGs2ExperienceDomain>(SharedThis(this));
        Formation = MakeShared<Formation::Domain::FGs2FormationDomain>(SharedThis(this));
        Friend = MakeShared<Friend::Domain::FGs2FriendDomain>(SharedThis(this));
        Freeze = MakeShared<Freeze::Domain::FGs2FreezeDomain>(SharedThis(this));
        Guard = MakeShared<Guard::Domain::FGs2GuardDomain>(SharedThis(this));
        Gateway = MakeShared<Gateway::Domain::FGs2GatewayDomain>(SharedThis(this));
        GlobalCounter = MakeShared<GlobalCounter::Domain::FGs2GlobalCounterDomain>(SharedThis(this));
        Grade = MakeShared<Grade::Domain::FGs2GradeDomain>(SharedThis(this));
        Guild = MakeShared<Guild::Domain::FGs2GuildDomain>(SharedThis(this));
        Identifier = MakeShared<Identifier::Domain::FGs2IdentifierDomain>(SharedThis(this));
        Idle = MakeShared<Idle::Domain::FGs2IdleDomain>(SharedThis(this));
        Inbox = MakeShared<Inbox::Domain::FGs2InboxDomain>(SharedThis(this));
        Inventory = MakeShared<Inventory::Domain::FGs2InventoryDomain>(SharedThis(this));
        JobQueue = MakeShared<JobQueue::Domain::FGs2JobQueueDomain>(SharedThis(this));
        Key = MakeShared<Key::Domain::FGs2KeyDomain>(SharedThis(this));
        Limit = MakeShared<Limit::Domain::FGs2LimitDomain>(SharedThis(this));
        Log = MakeShared<Log::Domain::FGs2LogDomain>(SharedThis(this));
        LoginReward = MakeShared<LoginReward::Domain::FGs2LoginRewardDomain>(SharedThis(this));
        Lock = MakeShared<Lock::Domain::FGs2LockDomain>(SharedThis(this));
        Lottery = MakeShared<Lottery::Domain::FGs2LotteryDomain>(SharedThis(this));
        Matchmaking = MakeShared<Matchmaking::Domain::FGs2MatchmakingDomain>(SharedThis(this));
        MegaField = MakeShared<MegaField::Domain::FGs2MegaFieldDomain>(SharedThis(this));
        Mission = MakeShared<Mission::Domain::FGs2MissionDomain>(SharedThis(this));
        Money = MakeShared<Money::Domain::FGs2MoneyDomain>(SharedThis(this));
        Money2 = MakeShared<Money2::Domain::FGs2Money2Domain>(SharedThis(this));
        News = MakeShared<News::Domain::FGs2NewsDomain>(SharedThis(this));
        Quest = MakeShared<Quest::Domain::FGs2QuestDomain>(SharedThis(this));
        Ranking = MakeShared<Ranking::Domain::FGs2RankingDomain>(SharedThis(this));
        Ranking2 = MakeShared<Ranking2::Domain::FGs2Ranking2Domain>(SharedThis(this));
        Realtime = MakeShared<Realtime::Domain::FGs2RealtimeDomain>(SharedThis(this));
        Schedule = MakeShared<Schedule::Domain::FGs2ScheduleDomain>(SharedThis(this));
        Script = MakeShared<Script::Domain::FGs2ScriptDomain>(SharedThis(this));
        SeasonRating = MakeShared<SeasonRating::Domain::FGs2SeasonRatingDomain>(SharedThis(this));
        SerialKey = MakeShared<SerialKey::Domain::FGs2SerialKeyDomain>(SharedThis(this));
        Showcase = MakeShared<Showcase::Domain::FGs2ShowcaseDomain>(SharedThis(this));
        SkillTree = MakeShared<SkillTree::Domain::FGs2SkillTreeDomain>(SharedThis(this));
        Stamina = MakeShared<Stamina::Domain::FGs2StaminaDomain>(SharedThis(this));
        StateMachine = MakeShared<StateMachine::Domain::FGs2StateMachineDomain>(SharedThis(this));
        Version = MakeShared<Version::Domain::FGs2VersionDomain>(SharedThis(this));
        
        const auto IssueTransactionAction = [this](Gs2::Core::Domain::Model::FIssueTransactionEventPtr e)
        {
            if (e->GetVerifyAction().IsValid())
            {
                SpeculativeExecutor::FSpeculativeExecutor::FPreparedCommitPtr PreparedCommit;
                const auto Error = SpeculativeExecutor::FSpeculativeExecutor::ExecuteVerifyAction(
                    AsShared(),
                    e->GetAccessToken(),
                    e->GetVerifyAction(),
                    e->GetRate(),
                    e->IsInverseVerify(),
                    &PreparedCommit
                );
                if (Error.IsValid())
                {
                    e->SetError(Error);
                    return;
                }
                e->SetPreparedCommit(PreparedCommit);
                return;
            }
            const auto Future = MakeShared<SpeculativeExecutor::FSpeculativeExecutor>(
                e->GetConsumeActions(),
                e->GetAcquireActions(),
                e->GetRate()
            )->Execute(
                AsShared(),
                e->GetAccessToken()
            );
            Future->StartSynchronousTask();
            if (Future->GetTask().IsError())
            {
                e->SetError(Future->GetTask().Error());
                return;
            }
            e->SetCommit(Future->GetTask().Result());
        };
        Account->OnIssueTransaction.AddLambda(IssueTransactionAction);
        AdReward->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Buff->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Chat->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Datastore->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Deploy->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Dictionary->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Distributor->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Enchant->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Enhance->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Exchange->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Experience->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Formation->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Friend->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Gateway->OnIssueTransaction.AddLambda(IssueTransactionAction);
        GlobalCounter->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Grade->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Guild->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Identifier->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Idle->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Inbox->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Inventory->OnIssueTransaction.AddLambda(IssueTransactionAction);
        JobQueue->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Key->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Limit->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Log->OnIssueTransaction.AddLambda(IssueTransactionAction);
        LoginReward->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Lock->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Lottery->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Matchmaking->OnIssueTransaction.AddLambda(IssueTransactionAction);
        MegaField->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Mission->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Money->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Money2->OnIssueTransaction.AddLambda(IssueTransactionAction);
        News->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Quest->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Ranking->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Ranking2->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Realtime->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Schedule->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Script->OnIssueTransaction.AddLambda(IssueTransactionAction);
        SeasonRating->OnIssueTransaction.AddLambda(IssueTransactionAction);
        SerialKey->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Showcase->OnIssueTransaction.AddLambda(IssueTransactionAction);
        SkillTree->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Stamina->OnIssueTransaction.AddLambda(IssueTransactionAction);
        StateMachine->OnIssueTransaction.AddLambda(IssueTransactionAction);
        Version->OnIssueTransaction.AddLambda(IssueTransactionAction);
        
    }

    void FGs2::UpdateCacheFromStampSheet(const FString Action, const FString Request, const FString Result, const TOptional<int32> TimeOffset) const
    {
        if (Disposed)
        {
            UE_LOG(Gs2Log, Error, TEXT("[WebSocketSession::OnNotification] FGs2 already disposed"));
            return;
        }
        if (Result.StartsWith("{\"message\":\""))
        {
            UE_LOG(Gs2Log, Error, TEXT("%s"), ToCStr(Result));
            return;
        }
        if (Action.Contains(":"))
        {
            auto Service = FString("");
            auto Method = FString("");
            Action.Split(FString(":"), &Service, &Method);
            
            if (Service == "Gs2Account")
            {
                Account->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2AdReward")
            {
                AdReward->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Auth")
            {
                Auth->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Buff")
            {
                Buff->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Chat")
            {
                Chat->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Datastore")
            {
                Datastore->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Dictionary")
            {
                Dictionary->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Distributor")
            {
                Distributor->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Enchant")
            {
                Enchant->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Enhance")
            {
                Enhance->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Exchange")
            {
                Exchange->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Experience")
            {
                Experience->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Formation")
            {
                Formation->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Friend")
            {
                Friend->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Gateway")
            {
                Gateway->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2GlobalCounter")
            {
                GlobalCounter->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Grade")
            {
                Grade->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Guild")
            {
                Guild->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Identifier")
            {
                Identifier->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Idle")
            {
                Idle->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Inbox")
            {
                Inbox->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Inventory")
            {
                Inventory->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2JobQueue")
            {
                JobQueue->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Key")
            {
                Key->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Limit")
            {
                Limit->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Log")
            {
                Log->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2LoginReward")
            {
                LoginReward->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Lock")
            {
                Lock->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Lottery")
            {
                Lottery->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Matchmaking")
            {
                Matchmaking->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2MegaField")
            {
                MegaField->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Mission")
            {
                Mission->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Money")
            {
                Money->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Money2")
            {
                Money2->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2News")
            {
                News->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Quest")
            {
                Quest->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Ranking")
            {
                Ranking->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Ranking2")
            {
                Ranking2->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Realtime")
            {
                Realtime->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Schedule")
            {
                Schedule->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Script")
            {
                Script->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2SeasonRating")
            {
                SeasonRating->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2SerialKey")
            {
                SerialKey->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Showcase")
            {
                Showcase->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2SkillTree")
            {
                SkillTree->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Stamina")
            {
                Stamina->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2StateMachine")
            {
                StateMachine->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Version")
            {
                Version->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
            }
        }
    }

    void FGs2::UpdateCacheFromStampTask(const FString Action, const FString Request, const FString Result, const TOptional<int32> TimeOffset) const
    {
        if (Disposed)
        {
            UE_LOG(Gs2Log, Error, TEXT("[WebSocketSession::OnNotification] FGs2 already disposed"));
            return;
        }
        if (Result.StartsWith("{\"message\":\""))
        {
            UE_LOG(Gs2Log, Error, TEXT("%s"), ToCStr(Result));
            return;
        }
        if (Action.Contains(":"))
        {
            auto Service = FString("");
            auto Method = FString("");
            Action.Split(FString(":"), &Service, &Method);
            
            if (Service == "Gs2Account")
            {
                Account->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2AdReward")
            {
                AdReward->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Auth")
            {
                Auth->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Buff")
            {
                Buff->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Chat")
            {
                Chat->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Datastore")
            {
                Datastore->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Dictionary")
            {
                Dictionary->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Distributor")
            {
                Distributor->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Enchant")
            {
                Enchant->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Enhance")
            {
                Enhance->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Exchange")
            {
                Exchange->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Experience")
            {
                Experience->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Formation")
            {
                Formation->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Friend")
            {
                Friend->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Gateway")
            {
                Gateway->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2GlobalCounter")
            {
                GlobalCounter->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Grade")
            {
                Grade->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Guild")
            {
                Guild->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Identifier")
            {
                Identifier->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Idle")
            {
                Idle->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Inbox")
            {
                Inbox->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Inventory")
            {
                Inventory->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2JobQueue")
            {
                JobQueue->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Key")
            {
                Key->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Limit")
            {
                Limit->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Log")
            {
                Log->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2LoginReward")
            {
                LoginReward->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Lock")
            {
                Lock->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Lottery")
            {
                Lottery->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Matchmaking")
            {
                Matchmaking->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2MegaField")
            {
                MegaField->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Mission")
            {
                Mission->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Money")
            {
                Money->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Money2")
            {
                Money2->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2News")
            {
                News->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Quest")
            {
                Quest->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Ranking")
            {
                Ranking->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Ranking2")
            {
                Ranking2->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Realtime")
            {
                Realtime->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Schedule")
            {
                Schedule->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Script")
            {
                Script->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2SeasonRating")
            {
                SeasonRating->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2SerialKey")
            {
                SerialKey->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Showcase")
            {
                Showcase->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2SkillTree")
            {
                SkillTree->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Stamina")
            {
                Stamina->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2StateMachine")
            {
                StateMachine->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
            if (Service == "Gs2Version")
            {
                Version->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
            }
        }
    }

    void FGs2::PushJobQueue(TOptional<FString> NamespaceName) const
    {
        if (NamespaceName.IsSet())
        {
            JobQueueDomain->Push(*NamespaceName);
        }
    }

    void FGs2::UpdateCacheFromJobResult(Gs2::JobQueue::Model::FJobPtr Job, Gs2::JobQueue::Model::FJobResultBodyPtr Result, const TOptional<int32> TimeOffset)
    {
        if (Disposed)
        {
            UE_LOG(Gs2Log, Error, TEXT("[WebSocketSession::OnNotification] FGs2 already disposed"));
            return;
        }
        if (!Job->GetScriptId().IsSet())
        {
            return;
        }
        const auto OwnerId = Script::Model::FScript::GetOwnerIdFromGrn(*Job->GetScriptId());
        if (!OwnerId.IsSet())
        {
            return;
        }
        if (*OwnerId == "system")
        {
            auto ScriptName = Script::Model::FScript::GetScriptNameFromGrn(*Job->GetScriptId());
            if (!ScriptName.IsSet())
            {
                return;
            }
            auto Service = FString("");
            auto Method = FString("");
            if (!TryParseJobResultScriptName(*ScriptName, Service, Method))
            {
                return;
            }

            if (!Result)
            {
                return;
            }

            if (Service == "account")
            {
                Account->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "ad_reward")
            {
                AdReward->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "auth")
            {
                Auth->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "buff")
            {
                Buff->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "chat")
            {
                Chat->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "datastore")
            {
                Datastore->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "dictionary")
            {
                Dictionary->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "distributor")
            {
                Distributor->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "enchant")
            {
                Enchant->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "enhance")
            {
                Enhance->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "exchange")
            {
                Exchange->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "experience")
            {
                Experience->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "formation")
            {
                Formation->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "friend")
            {
                Friend->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "gateway")
            {
                Gateway->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "global_counter")
            {
                GlobalCounter->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "grade")
            {
                Grade->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "guild")
            {
                Guild->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "identifier")
            {
                Identifier->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "idle")
            {
                Idle->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "inbox")
            {
                Inbox->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "inventory")
            {
                Inventory->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "job_queue")
            {
                JobQueue->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "key")
            {
                Key->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "limit")
            {
                Limit->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "log")
            {
                Log->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "login_reward")
            {
                LoginReward->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "lock")
            {
                Lock->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "lottery")
            {
                Lottery->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "matchmaking")
            {
                Matchmaking->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "megaField")
            {
                MegaField->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "mission")
            {
                Mission->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "money")
            {
                Money->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "money2")
            {
                Money2->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "news")
            {
                News->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "quest")
            {
                Quest->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "ranking")
            {
                Ranking->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "ranking2")
            {
                Ranking2->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "realtime")
            {
                Realtime->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "schedule")
            {
                Schedule->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "script")
            {
                Script->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "season_rating")
            {
                SeasonRating->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "serial_key")
            {
                SerialKey->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "showcase")
            {
                Showcase->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "skill_tree")
            {
                SkillTree->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "stamina")
            {
                Stamina->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "state_machine")
            {
                StateMachine->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
            if (Service == "version")
            {
                Version->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
            }
        }
    }

    FGs2::FDispatchTask::FDispatchTask(
        const TSharedPtr<FGs2> Self,
        const Gs2::Auth::Model::FAccessTokenPtr AccessToken
    ): Self(Self), AccessToken(AccessToken)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2::FDispatchTask::Action(
        TSharedPtr<TSharedPtr<void>> Result
    )
    {
        {
            const auto Future = Self->Distributor->Dispatch(AccessToken);
            Future->StartSynchronousTask();
            if (Future->GetTask().IsError())
            {
                return Future->GetTask().Error();
            }
            Future->EnsureCompletion();
        }
        {
            const auto Future = Self->JobQueue->Dispatch(AccessToken);
            Future->StartSynchronousTask();
            if (Future->GetTask().IsError())
            {
                return Future->GetTask().Error();
            }
            Future->EnsureCompletion();
        }
        
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2::FDispatchTask>> FGs2::Dispatch(
        Gs2::Auth::Model::FAccessTokenPtr AccessToken
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FDispatchTask>>(SharedThis(this), AccessToken);
    }

    FGs2::FDispatchByUserIdTask::FDispatchByUserIdTask(
        const TSharedPtr<FGs2> Self,
        const FString UserId
    ):
        Self(Self),
        UserId(UserId)
    {
        
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2::FDispatchByUserIdTask::Action(
        TSharedPtr<TSharedPtr<void>> Result
    )
    {
        {
            const auto Future = Self->Distributor->DispatchByUserId(UserId);
            Future->StartSynchronousTask();
            if (Future->GetTask().IsError())
            {
                return Future->GetTask().Error();
            }
            Future->EnsureCompletion();
        }
        {
            const auto Future = Self->JobQueue->DispatchByUserId(UserId);
            Future->StartSynchronousTask();
            if (Future->GetTask().IsError())
            {
                return Future->GetTask().Error();
            }
            Future->EnsureCompletion();
        }
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2::FDispatchByUserIdTask>> FGs2::DispatchByUserId(
        const FString UserId
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FDispatchByUserIdTask>>(SharedThis(this), UserId);
    }

    FGs2::FLoadUserDataTask::FLoadUserDataTask(
        const TSharedPtr<FGs2> Self,
        const Gs2::Auth::Model::FAccessTokenPtr AccessToken
    ): Self(Self), AccessToken(AccessToken)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2::FLoadUserDataTask::Action(
        TSharedPtr<TSharedPtr<int32>> Result
    )
    {
        if (!AccessToken.IsValid())
        {
            const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
            Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("accessToken"), TEXT("accessToken is required."), TEXT("required")));
            return MakeShared<Gs2::Core::Model::FBadRequestError>(Details);
        }
        if (Self->Account == nullptr)
        {
            Self->Initialize();
        }
        const auto Future = Self->Distributor->LoadUserData(AccessToken);
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        *Result = Future->GetTask().Result();
        Future->EnsureCompletion();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2::FLoadUserDataTask>> FGs2::LoadUserData(
        Gs2::Auth::Model::FAccessTokenPtr AccessToken
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FLoadUserDataTask>>(SharedThis(this), AccessToken);
    }

    FGs2::FLoadMasterDataTask::FLoadMasterDataTask(
        const TSharedPtr<FGs2> Self,
        const TArray<Gs2::Distributor::Model::FMasterDataTargetPtr> Targets
    ): Self(Self), Targets(Targets)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2::FLoadMasterDataTask::Action(
        TSharedPtr<TSharedPtr<int32>> Result
    )
    {
        if (Self->Account == nullptr)
        {
            Self->Initialize();
        }
        const auto Future = Self->Distributor->LoadMasterData(Targets);
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        *Result = Future->GetTask().Result();
        Future->EnsureCompletion();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2::FLoadMasterDataTask>> FGs2::LoadMasterData(
        const TArray<Gs2::Distributor::Model::FMasterDataTargetPtr> Targets
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FLoadMasterDataTask>>(SharedThis(this), Targets);
    }

    int32 FGs2::ReplaceMasterData(
        const FString& Service,
        const FString& NamespaceName,
        const FMasterDataEntries& Entries
    ) const
    {
        if (Disposed)
        {
            UE_LOG(Gs2Log, Error, TEXT("[FGs2::ReplaceMasterData] FGs2 already disposed"));
            return 0;
        }
        if (Service == "buff") return Buff->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "chat") return Chat->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "dictionary") return Dictionary->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "distributor") return Distributor->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "enchant") return Enchant->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "enhance") return Enhance->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "exchange") return Exchange->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "experience") return Experience->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "formation") return Formation->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "global_counter") return GlobalCounter->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "grade") return Grade->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "guild") return Guild->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "idle") return Idle->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "inventory") return Inventory->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "limit") return Limit->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "login_reward") return LoginReward->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "lottery") return Lottery->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "matchmaking") return Matchmaking->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "mega_field") return MegaField->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "mission") return Mission->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "money2") return Money2->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "quest") return Quest->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "ranking") return Ranking->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "ranking2") return Ranking2->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "season_rating") return SeasonRating->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "skill_tree") return SkillTree->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "stamina") return Stamina->ReplaceMasterData(NamespaceName, Entries);
        if (Service == "version") return Version->ReplaceMasterData(NamespaceName, Entries);
        return 0;
    }

    TOptional<FString> FGs2::PutUserData(
        const FString Service,
        const TOptional<FString> NamespaceName,
        const TOptional<FString> UserId,
        const TOptional<int32> TimeOffset,
        const FString Kind,
        const FString Payload
    ) const
    {
        if (Disposed)
        {
            UE_LOG(Gs2Log, Error, TEXT("[FGs2::PutUserData] FGs2 already disposed"));
            return TOptional<FString>();
        }
        if (Service == "account")
        {
            return Account->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "ad_reward")
        {
            return AdReward->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "auth")
        {
            return Auth->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "buff")
        {
            return Buff->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "chat")
        {
            return Chat->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "datastore")
        {
            return Datastore->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "deploy")
        {
            return Deploy->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "dictionary")
        {
            return Dictionary->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "distributor")
        {
            return Distributor->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "enchant")
        {
            return Enchant->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "enhance")
        {
            return Enhance->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "exchange")
        {
            return Exchange->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "experience")
        {
            return Experience->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "formation")
        {
            return Formation->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "freeze")
        {
            return Freeze->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "friend")
        {
            return Friend->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "gateway")
        {
            return Gateway->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "global_counter")
        {
            return GlobalCounter->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "grade")
        {
            return Grade->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "guard")
        {
            return Guard->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "guild")
        {
            return Guild->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "identifier")
        {
            return Identifier->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "idle")
        {
            return Idle->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "inbox")
        {
            return Inbox->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "inventory")
        {
            return Inventory->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "job_queue")
        {
            return JobQueue->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "key")
        {
            return Key->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "limit")
        {
            return Limit->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "lock")
        {
            return Lock->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "log")
        {
            return Log->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "login_reward")
        {
            return LoginReward->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "lottery")
        {
            return Lottery->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "matchmaking")
        {
            return Matchmaking->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "mega_field")
        {
            return MegaField->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "mission")
        {
            return Mission->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "money")
        {
            return Money->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "money2")
        {
            return Money2->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "news")
        {
            return News->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "quest")
        {
            return Quest->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "ranking")
        {
            return Ranking->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "ranking2")
        {
            return Ranking2->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "realtime")
        {
            return Realtime->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "schedule")
        {
            return Schedule->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "script")
        {
            return Script->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "season_rating")
        {
            return SeasonRating->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "serial_key")
        {
            return SerialKey->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "showcase")
        {
            return Showcase->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "skill_tree")
        {
            return SkillTree->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "stamina")
        {
            return Stamina->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "state_machine")
        {
            return StateMachine->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        if (Service == "version")
        {
            return Version->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }
        return TOptional<FString>();
    }

    bool FGs2::SetListCached(
        const FString Service,
        const TOptional<int32> TimeOffset,
        const FString Kind,
        const FString ParentKey
    ) const
    {
        if (Disposed)
        {
            UE_LOG(Gs2Log, Error, TEXT("[FGs2::SetListCached] FGs2 already disposed"));
            return false;
        }
        if (Service == "account")
        {
            return Account->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "ad_reward")
        {
            return AdReward->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "auth")
        {
            return Auth->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "buff")
        {
            return Buff->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "chat")
        {
            return Chat->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "datastore")
        {
            return Datastore->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "deploy")
        {
            return Deploy->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "dictionary")
        {
            return Dictionary->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "distributor")
        {
            return Distributor->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "enchant")
        {
            return Enchant->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "enhance")
        {
            return Enhance->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "exchange")
        {
            return Exchange->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "experience")
        {
            return Experience->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "formation")
        {
            return Formation->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "freeze")
        {
            return Freeze->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "friend")
        {
            return Friend->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "gateway")
        {
            return Gateway->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "global_counter")
        {
            return GlobalCounter->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "grade")
        {
            return Grade->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "guard")
        {
            return Guard->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "guild")
        {
            return Guild->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "identifier")
        {
            return Identifier->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "idle")
        {
            return Idle->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "inbox")
        {
            return Inbox->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "inventory")
        {
            return Inventory->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "job_queue")
        {
            return JobQueue->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "key")
        {
            return Key->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "limit")
        {
            return Limit->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "lock")
        {
            return Lock->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "log")
        {
            return Log->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "login_reward")
        {
            return LoginReward->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "lottery")
        {
            return Lottery->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "matchmaking")
        {
            return Matchmaking->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "mega_field")
        {
            return MegaField->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "mission")
        {
            return Mission->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "money")
        {
            return Money->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "money2")
        {
            return Money2->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "news")
        {
            return News->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "quest")
        {
            return Quest->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "ranking")
        {
            return Ranking->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "ranking2")
        {
            return Ranking2->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "realtime")
        {
            return Realtime->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "schedule")
        {
            return Schedule->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "script")
        {
            return Script->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "season_rating")
        {
            return SeasonRating->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "serial_key")
        {
            return SerialKey->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "showcase")
        {
            return Showcase->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "skill_tree")
        {
            return SkillTree->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "stamina")
        {
            return Stamina->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "state_machine")
        {
            return StateMachine->SetListCached(TimeOffset, Kind, ParentKey);
        }
        if (Service == "version")
        {
            return Version->SetListCached(TimeOffset, Kind, ParentKey);
        }
        return false;
    }

    FGs2::FDisconnectTask::FDisconnectTask(const TSharedPtr<FGs2> Self): Self(Self)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2::FDisconnectTask::Action(
        TSharedPtr<TSharedPtr<void*>> Result
    )
    {
        const auto RestCloseFuture = Self->RestSession->Close();
        RestCloseFuture->StartSynchronousTask();
        if (RestCloseFuture->GetTask().IsError())
        {
            return RestCloseFuture->GetTask().Error();
        }
        RestCloseFuture->EnsureCompletion();
        
        if (Self->WebSocketSession.IsValid())
        {
            const auto WebSocketCloseFuture = Self->WebSocketSession->Close();
            WebSocketCloseFuture->StartSynchronousTask();
            if (WebSocketCloseFuture->GetTask().IsError())
            {
                return WebSocketCloseFuture->GetTask().Error();
            }
            WebSocketCloseFuture->EnsureCompletion();
        }
        
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2::FDisconnectTask>> FGs2::Disconnect()
    {
        return Gs2::Core::Util::New<FAsyncTask<FDisconnectTask>>(SharedThis(this));
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2::TransactionExecute(const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const TSharedPtr<TArray<Gs2::Core::Model::FConsumeActionPtr>>& ConsumeActions,
        const TSharedPtr<TArray<Gs2::Core::Model::FAcquireActionPtr>>& AcquireAction,
        TBigInt<1024, false> Rate
    )
    {
        const auto Future = MakeShared<SpeculativeExecutor::FSpeculativeExecutor>(
            ConsumeActions,
            AcquireAction,
            Rate
        )->Execute(
            AsShared(),
            AccessToken
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        return nullptr;
    }
}
