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

#include "Core/Domain/Service/Gs2ServiceRoute.h"
#include "Core/Gs2Constant.h"
#include "Core/Net/Rest/Task/RestCloseTask.h"
#include "Core/Net/WebSocket/Task/WebSocketCloseTask.h"
#include "Distributor/Domain/Gs2Distributor.h"
#include "Distributor/Gs2DistributorRestClient.h"
#include "Distributor/Model/UserDataEntry.h"
#include "Distributor/Request/DescribeUserDataRequest.h"
#include "Distributor/Result/DescribeUserDataResult.h"
#include "JobQueue/Domain/Gs2JobQueue.h"
#include "JobQueue/Domain/Model/JobAccessToken.h"
#include "JobQueue/Domain/Model/UserAccessToken.h"
#include "Script/Domain/Gs2Script.h"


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
                    auto ServiceName = FString("");
                    auto Method = FString("");
                    Message->GetSubject()->Split(FString(":"), &ServiceName, &Method);
                    for (const auto& Route : Service::Routes())
                    {
                        if (Route.HandleNotification != nullptr && ServiceName == Route.ActionName)
                        {
                            Route.HandleNotification(*this, Method, *Message->GetPayload());
                        }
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
        for (const auto& Route : Service::Routes())
        {
            Route.Initialize(*this, SharedThis(this));
        }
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
        for (const auto& Route : Service::Routes())
        {
            if (Route.OnIssueTransaction != nullptr)
            {
                Route.OnIssueTransaction(*this, IssueTransactionAction);
            }
        }
        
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
            auto ServiceName = FString("");
            auto Method = FString("");
            Action.Split(FString(":"), &ServiceName, &Method);
            
            for (const auto& Route : Service::Routes())
            {
                if (Route.UpdateCacheFromStampSheet != nullptr && ServiceName == Route.ActionName)
                {
                    Route.UpdateCacheFromStampSheet(*this, Method, Request, Result, TimeOffset);
                }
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
            auto ServiceName = FString("");
            auto Method = FString("");
            Action.Split(FString(":"), &ServiceName, &Method);
            
            for (const auto& Route : Service::Routes())
            {
                if (Route.UpdateCacheFromStampTask != nullptr && ServiceName == Route.ActionName)
                {
                    Route.UpdateCacheFromStampTask(*this, Method, Request, Result, TimeOffset);
                }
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
            auto ServiceName = FString("");
            auto Method = FString("");
            if (!TryParseJobResultScriptName(*ScriptName, ServiceName, Method))
            {
                return;
            }

            if (!Result)
            {
                return;
            }

            for (const auto& Route : Service::Routes())
            {
                if (Route.UpdateCacheFromJobResult != nullptr && ServiceName == Route.JobName)
                {
                    Route.UpdateCacheFromJobResult(*this, Method, Job, Result, TimeOffset);
                }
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
        const FString& ServiceName,
        const FString& NamespaceName,
        const FMasterDataEntries& Entries
    ) const
    {
        if (Disposed)
        {
            UE_LOG(Gs2Log, Error, TEXT("[FGs2::ReplaceMasterData] FGs2 already disposed"));
            return 0;
        }
        for (const auto& Route : Service::Routes())
        {
            if (Route.ReplaceMasterData != nullptr && ServiceName == Route.DataName)
            {
                return Route.ReplaceMasterData(*this, NamespaceName, Entries);
            }
        }
        return 0;
    }

    TOptional<FString> FGs2::PutUserData(
        const FString ServiceName,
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
        for (const auto& Route : Service::Routes())
        {
            if (Route.PutUserData != nullptr && ServiceName == Route.DataName)
            {
                return Route.PutUserData(*this, NamespaceName, UserId, TimeOffset, Kind, Payload);
            }
        }
        return TOptional<FString>();
    }

    bool FGs2::SetListCached(
        const FString ServiceName,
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
        for (const auto& Route : Service::Routes())
        {
            if (Route.SetListCached != nullptr && ServiceName == Route.DataName)
            {
                return Route.SetListCached(*this, TimeOffset, Kind, ParentKey);
            }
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
