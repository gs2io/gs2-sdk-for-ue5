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

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Model/IssueTransactionEvent.h"

// FGs2 からサービスごとのドメインへの振り分け。
// 全サービスのドメインのヘッダーを 1 つの .cpp で読むと、コンパイルに何分もかかる（TSharedPtr の展開が
// 型の数の 2 乗で遅くなる）。サービスのヘッダーを読むのは、そのサービスの <Service>Route.cpp だけにする。
namespace Gs2::Core::Domain::Service
{
    typedef TFunction<void(Gs2::Core::Domain::Model::FIssueTransactionEventPtr)> FIssueTransactionAction;

    // 扱わない呼び出しは nullptr
    struct FGs2ServiceRoute
    {
        // 通知・スタンプシート・スタンプタスクでの名前（Gs2Account など）
        const TCHAR* ActionName = nullptr;
        // ジョブの結果での名前
        const TCHAR* JobName = nullptr;
        // 一括取得での名前
        const TCHAR* DataName = nullptr;

        void (*Initialize)(FGs2& Gs2, const TSharedRef<FGs2>& Self) = nullptr;
        void (*OnIssueTransaction)(const FGs2& Gs2, const FIssueTransactionAction& Action) = nullptr;
        void (*HandleNotification)(const FGs2& Gs2, const FString& Method, const FString& Payload) = nullptr;
        void (*UpdateCacheFromStampSheet)(const FGs2& Gs2, const FString& Method, const FString& Request, const FString& Result, const TOptional<int32>& TimeOffset) = nullptr;
        void (*UpdateCacheFromStampTask)(const FGs2& Gs2, const FString& Method, const FString& Request, const FString& Result, const TOptional<int32>& TimeOffset) = nullptr;
        void (*UpdateCacheFromJobResult)(const FGs2& Gs2, const FString& Method, const Gs2::JobQueue::Model::FJobPtr& Job, const Gs2::JobQueue::Model::FJobResultBodyPtr& Result, const TOptional<int32>& TimeOffset) = nullptr;
        TOptional<FString> (*PutUserData)(const FGs2& Gs2, const TOptional<FString>& NamespaceName, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset, const FString& Kind, const FString& Payload) = nullptr;
        bool (*SetListCached)(const FGs2& Gs2, const TOptional<int32>& TimeOffset, const FString& Kind, const FString& ParentKey) = nullptr;
        int32 (*ReplaceMasterData)(const FGs2& Gs2, const FString& NamespaceName, const FMasterDataEntries& Entries) = nullptr;
    };

    // <Service>Route.cpp で使う。使った関数だけが実体化されるので、ドメインに無い関数があってもよい
    template<typename TDomain, TSharedPtr<TDomain> FGs2::* Member>
    struct TGs2ServiceRoute
    {
        static void Initialize(FGs2& Gs2, const TSharedRef<FGs2>& Self)
        {
            Gs2.*Member = MakeShared<TDomain>(Self);
        }

        static void OnIssueTransaction(const FGs2& Gs2, const FIssueTransactionAction& Action)
        {
            (Gs2.*Member)->OnIssueTransaction.AddLambda(Action);
        }

        static void HandleNotification(const FGs2& Gs2, const FString& Method, const FString& Payload)
        {
            (Gs2.*Member)->HandleNotification(Method, Payload);
        }

        static void UpdateCacheFromStampSheet(const FGs2& Gs2, const FString& Method, const FString& Request, const FString& Result, const TOptional<int32>& TimeOffset)
        {
            (Gs2.*Member)->UpdateCacheFromStampSheet(Method, Request, Result, TimeOffset);
        }

        static void UpdateCacheFromStampTask(const FGs2& Gs2, const FString& Method, const FString& Request, const FString& Result, const TOptional<int32>& TimeOffset)
        {
            (Gs2.*Member)->UpdateCacheFromStampTask(Method, Request, Result, TimeOffset);
        }

        static void UpdateCacheFromJobResult(const FGs2& Gs2, const FString& Method, const Gs2::JobQueue::Model::FJobPtr& Job, const Gs2::JobQueue::Model::FJobResultBodyPtr& Result, const TOptional<int32>& TimeOffset)
        {
            (Gs2.*Member)->UpdateCacheFromJobResult(Method, Job, Result, TimeOffset);
        }

        static TOptional<FString> PutUserData(const FGs2& Gs2, const TOptional<FString>& NamespaceName, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset, const FString& Kind, const FString& Payload)
        {
            return (Gs2.*Member)->PutUserData(NamespaceName, UserId, TimeOffset, Kind, Payload);
        }

        static bool SetListCached(const FGs2& Gs2, const TOptional<int32>& TimeOffset, const FString& Kind, const FString& ParentKey)
        {
            return (Gs2.*Member)->SetListCached(TimeOffset, Kind, ParentKey);
        }

        static int32 ReplaceMasterData(const FGs2& Gs2, const FString& NamespaceName, const FMasterDataEntries& Entries)
        {
            return (Gs2.*Member)->ReplaceMasterData(NamespaceName, Entries);
        }
    };

    FGs2ServiceRoute AccountRoute();
    FGs2ServiceRoute AdRewardRoute();
    FGs2ServiceRoute AuthRoute();
    FGs2ServiceRoute BuffRoute();
    FGs2ServiceRoute ChatRoute();
    FGs2ServiceRoute DatastoreRoute();
    FGs2ServiceRoute DeployRoute();
    FGs2ServiceRoute DictionaryRoute();
    FGs2ServiceRoute DistributorRoute();
    FGs2ServiceRoute EnchantRoute();
    FGs2ServiceRoute EnhanceRoute();
    FGs2ServiceRoute ExchangeRoute();
    FGs2ServiceRoute ExperienceRoute();
    FGs2ServiceRoute FormationRoute();
    FGs2ServiceRoute FriendRoute();
    FGs2ServiceRoute FreezeRoute();
    FGs2ServiceRoute GuardRoute();
    FGs2ServiceRoute GatewayRoute();
    FGs2ServiceRoute GlobalCounterRoute();
    FGs2ServiceRoute GradeRoute();
    FGs2ServiceRoute GuildRoute();
    FGs2ServiceRoute IdentifierRoute();
    FGs2ServiceRoute IdleRoute();
    FGs2ServiceRoute InboxRoute();
    FGs2ServiceRoute InventoryRoute();
    FGs2ServiceRoute JobQueueRoute();
    FGs2ServiceRoute KeyRoute();
    FGs2ServiceRoute LimitRoute();
    FGs2ServiceRoute LogRoute();
    FGs2ServiceRoute LoginRewardRoute();
    FGs2ServiceRoute LockRoute();
    FGs2ServiceRoute LotteryRoute();
    FGs2ServiceRoute MatchmakingRoute();
    FGs2ServiceRoute MegaFieldRoute();
    FGs2ServiceRoute MissionRoute();
    FGs2ServiceRoute MoneyRoute();
    FGs2ServiceRoute Money2Route();
    FGs2ServiceRoute NewsRoute();
    FGs2ServiceRoute QuestRoute();
    FGs2ServiceRoute RankingRoute();
    FGs2ServiceRoute Ranking2Route();
    FGs2ServiceRoute RealtimeRoute();
    FGs2ServiceRoute ScheduleRoute();
    FGs2ServiceRoute ScriptRoute();
    FGs2ServiceRoute SeasonRatingRoute();
    FGs2ServiceRoute SerialKeyRoute();
    FGs2ServiceRoute ShowcaseRoute();
    FGs2ServiceRoute SkillTreeRoute();
    FGs2ServiceRoute StaminaRoute();
    FGs2ServiceRoute StateMachineRoute();
    FGs2ServiceRoute VersionRoute();

    // FGs2::Initialize で作る順
    const TArray<FGs2ServiceRoute>& Routes();
}
