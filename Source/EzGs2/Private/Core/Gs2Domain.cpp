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

#include "Core/Gs2Domain.h"

#include "Core/Gs2DomainServiceFactory.h"
#include "Distributor/Domain/EzGs2Distributor.h"

namespace Gs2::UE5::Core::Domain
{
    void FGs2Domain::Initialize()
    {
        Account = ServiceFactory::CreateAccount(Super->Account, Connection);
        AdReward = ServiceFactory::CreateAdReward(Super->AdReward, Connection);
        Auth = ServiceFactory::CreateAuth(Super->Auth, Connection);
        Buff = ServiceFactory::CreateBuff(Super->Buff, Connection);
        Chat = ServiceFactory::CreateChat(Super->Chat, Connection);
        Datastore = ServiceFactory::CreateDatastore(Super->Datastore, Connection);
        Dictionary = ServiceFactory::CreateDictionary(Super->Dictionary, Connection);
        Distributor = ServiceFactory::CreateDistributor(Super->Distributor, Connection);
        Enchant = ServiceFactory::CreateEnchant(Super->Enchant, Connection);
        Enhance = ServiceFactory::CreateEnhance(Super->Enhance, Connection);
        Exchange = ServiceFactory::CreateExchange(Super->Exchange, Connection);
        Experience = ServiceFactory::CreateExperience(Super->Experience, Connection);
        Formation = ServiceFactory::CreateFormation(Super->Formation, Connection);
        Friend = ServiceFactory::CreateFriend(Super->Friend, Connection);
        Gateway = ServiceFactory::CreateGateway(Super->Gateway, Connection);
        GlobalCounter = ServiceFactory::CreateGlobalCounter(Super->GlobalCounter, Connection);
        Grade = ServiceFactory::CreateGrade(Super->Grade, Connection);
        Guild = ServiceFactory::CreateGuild(Super->Guild, Connection);
        Inbox = ServiceFactory::CreateInbox(Super->Inbox, Connection);
        Idle = ServiceFactory::CreateIdle(Super->Idle, Connection);
        Inventory = ServiceFactory::CreateInventory(Super->Inventory, Connection);
        JobQueue = ServiceFactory::CreateJobQueue(Super->JobQueue, Connection);
        Limit = ServiceFactory::CreateLimit(Super->Limit, Connection);
        LoginReward = ServiceFactory::CreateLoginReward(Super->LoginReward, Connection);
        Lottery = ServiceFactory::CreateLottery(Super->Lottery, Connection);
        Matchmaking = ServiceFactory::CreateMatchmaking(Super->Matchmaking, Connection);
        MegaField = ServiceFactory::CreateMegaField(Super->MegaField, Connection);
        Mission = ServiceFactory::CreateMission(Super->Mission, Connection);
        Money = ServiceFactory::CreateMoney(Super->Money, Connection);
        Money2 = ServiceFactory::CreateMoney2(Super->Money2, Connection);
        News = ServiceFactory::CreateNews(Super->News, Connection);
        Quest = ServiceFactory::CreateQuest(Super->Quest, Connection);
        Ranking = ServiceFactory::CreateRanking(Super->Ranking, Connection);
        Ranking2 = ServiceFactory::CreateRanking2(Super->Ranking2, Connection);
        Realtime = ServiceFactory::CreateRealtime(Super->Realtime, Connection);
        Schedule = ServiceFactory::CreateSchedule(Super->Schedule, Connection);
        SeasonRating = ServiceFactory::CreateSeasonRating(Super->SeasonRating, Connection);
        SerialKey = ServiceFactory::CreateSerialKey(Super->SerialKey, Connection);
        Showcase = ServiceFactory::CreateShowcase(Super->Showcase, Connection);
        SkillTree = ServiceFactory::CreateSkillTree(Super->SkillTree, Connection);
        Stamina = ServiceFactory::CreateStamina(Super->Stamina, Connection);
        StateMachine = ServiceFactory::CreateStateMachine(Super->StateMachine, Connection);
        Version = ServiceFactory::CreateVersion(Super->Version, Connection);
    }

    FGs2Domain::FGs2Domain(
        Util::FGs2ConnectionPtr Connection,
        FString DistributorNamespaceName
    ): Connection(Connection)
    {
        Super = MakeShared<Gs2::Core::Domain::FGs2>(
            Connection->RestSession(),
            Connection->WebSocketSession(),
            DistributorNamespaceName
        );
        Super->Initialize();

        this->Initialize();
    }
    
    FGs2Domain::FGs2Domain(
        FGs2Domain& From
    ):
        Connection(From.Connection),
        Super(From.Super),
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
        Gateway(From.Gateway),
        GlobalCounter(From.GlobalCounter),
        Grade(From.Grade),
        Guild(From.Guild),
        Idle(From.Idle),
        Inbox(From.Inbox),
        Inventory(From.Inventory),
        JobQueue(From.JobQueue),
        Limit(From.Limit),
        LoginReward(From.LoginReward),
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
        SeasonRating(From.SeasonRating),
        SerialKey(From.SerialKey),
        Showcase(From.Showcase),
        SkillTree(From.SkillTree),
        Stamina(From.Stamina),
        StateMachine(From.StateMachine),
        Version(From.Version)
    {
    }

    FGs2Domain::FGs2Domain(
        Gs2::Core::Domain::FGs2Ptr Gs2
    ): Connection(
        MakeShared<Util::FGs2Connection>(
            Gs2->RestSession->Credential(),
            Gs2->RestSession->Region()
        )
    )
    {
        Super = Gs2;

        this->Initialize();
    }

    FGs2Domain::FLoginTask::FLoginTask(
        const TSharedPtr<FGs2Domain> Self,
        const TSharedPtr<Util::IAuthenticator> Authenticator,
        const FString UserId,
        const FString Password
    ):
        Self(Self),
        Authenticator(Authenticator),
        UserId(UserId),
        Password(Password)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Domain::FLoginTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Util::FGameSession>> Result
    )
    {
        auto GameSession = MakeShared<Gs2::UE5::Util::FGameSession>(
            Authenticator,
            Self->Connection,
            UserId,
            Password
        );
        auto Future = GameSession->Refresh();
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        Future->EnsureCompletion();
        *Result = GameSession;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Domain::FLoginTask>> FGs2Domain::Login(
        const TSharedPtr<Util::IAuthenticator> Authenticator,
        const FString UserId,
        const FString Password
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FLoginTask>>(
            AsShared(),
            Authenticator,
            UserId,
            Password
        );
    }

    FGs2Domain::FDispatchTask::FDispatchTask(
        const TSharedPtr<FGs2Domain> Self,
        const Gs2::UE5::Util::FGameSessionPtr GameSession
    ): Self(Self), GameSession(GameSession)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Domain::FDispatchTask::Action(
        TSharedPtr<TSharedPtr<void>> Result
    )
    {
        const auto Future = Self->Super->Dispatch(GameSession->AccessToken());
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        Future->EnsureCompletion();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Domain::FDispatchTask>> FGs2Domain::Dispatch(
        Gs2::UE5::Util::FGameSessionPtr GameSession
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FDispatchTask>>(AsShared(), GameSession);
    }

    FGs2Domain::FLoadUserDataTask::FLoadUserDataTask(
        const TSharedPtr<FGs2Domain> Self,
        const Gs2::UE5::Util::FGameSessionPtr GameSession
    ): Self(Self), GameSession(GameSession)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Domain::FLoadUserDataTask::Action(
        TSharedPtr<TSharedPtr<int32>> Result
    )
    {
        const auto Future = Self->Super->LoadUserData(GameSession->AccessToken());
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        *Result = Future->GetTask().Result();
        Future->EnsureCompletion();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Domain::FLoadUserDataTask>> FGs2Domain::LoadUserData(
        Gs2::UE5::Util::FGameSessionPtr GameSession
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FLoadUserDataTask>>(AsShared(), GameSession);
    }

    FGs2Domain::FLoadMasterDataTask::FLoadMasterDataTask(
        const TSharedPtr<FGs2Domain> Self,
        const TArray<Gs2::UE5::Distributor::Model::FEzMasterDataTargetPtr> Targets
    ): Self(Self), Targets(Targets)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Domain::FLoadMasterDataTask::Action(
        TSharedPtr<TSharedPtr<int32>> Result
    )
    {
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

    TSharedPtr<FAsyncTask<FGs2Domain::FLoadMasterDataTask>> FGs2Domain::LoadMasterData(
        const TArray<Gs2::UE5::Distributor::Model::FEzMasterDataTargetPtr> Targets
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FLoadMasterDataTask>>(AsShared(), Targets);
    }

    FGs2Domain::FDisconnectTask::FDisconnectTask(
        const TSharedPtr<FGs2Domain> Self
    ): Self(Self)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Domain::FDisconnectTask::Action(TSharedPtr<TSharedPtr<void>> Result)
    {
        const auto Future = Self->Connection->Disconnect();
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        Future->EnsureCompletion();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Domain::FDisconnectTask>> FGs2Domain::Disconnect()
    {
        return Gs2::Core::Util::New<FAsyncTask<FDisconnectTask>>(AsShared());
    }
}
