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

#if defined(_MSC_VER)
#pragma warning (push)
#pragma warning (disable: 4458) // Declaration hides class member
#elif defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wshadow" // declaration shadows a field of
#endif

// ReSharper disable CppUnusedIncludeDirective

#include "Ranking2/Domain/Gs2Ranking2.h"
#include "Ranking2/Domain/Model/Namespace.h"
#include "Ranking2/Domain/Model/IgnoreUser.h"
#include "Ranking2/Domain/Model/RankingReset.h"
#include "Ranking2/Domain/Model/GlobalRankingModel.h"
#include "Ranking2/Domain/Model/GlobalRankingModelMaster.h"
#include "Ranking2/Domain/Model/GlobalRankingScore.h"
#include "Ranking2/Domain/Model/GlobalRankingReceivedReward.h"
#include "Ranking2/Domain/Model/GlobalRankingSeason.h"
#include "Ranking2/Domain/Model/GlobalRankingData.h"
#include "Ranking2/Domain/Model/ClusterRankingModel.h"
#include "Ranking2/Domain/Model/ClusterRankingModelMaster.h"
#include "Ranking2/Domain/Model/ClusterRankingScore.h"
#include "Ranking2/Domain/Model/ClusterRankingReceivedReward.h"
#include "Ranking2/Domain/Model/ClusterRankingSeason.h"
#include "Ranking2/Domain/Model/ClusterRankingData.h"
#include "Ranking2/Domain/Model/SubscribeRankingModel.h"
#include "Ranking2/Domain/Model/SubscribeRankingModelMaster.h"
#include "Ranking2/Domain/Model/SubscribeRankingSeason.h"
#include "Ranking2/Domain/Model/Subscribe.h"
#include "Ranking2/Domain/Model/SubscribeRankingScore.h"
#include "Ranking2/Domain/Model/SubscribeRankingData.h"
#include "Ranking2/Domain/Model/CurrentRankingMaster.h"
#include "Ranking2/Domain/Model/SubscribeUser.h"
#include "Ranking2/Domain/Model/User.h"
#include "Ranking2/Domain/Model/UserAccessToken.h"
#include "Ranking2/Model/Cache/GlobalRankingReceivedReward.h"
#include "Ranking2/Model/Cache/ClusterRankingReceivedReward.h"

#include "Ranking2/Model/Cache/Namespace.h"
#include "Ranking2/Model/Cache/GlobalRankingModelMaster.h"
#include "Ranking2/Model/Cache/SubscribeRankingModelMaster.h"
#include "Ranking2/Model/Cache/ClusterRankingModelMaster.h"
#include "Ranking2/Model/Cache/CurrentRankingMaster.h"
#include "Ranking2/Model/Cache/GlobalRankingModel.h"
#include "Ranking2/Model/Cache/GlobalRankingScore.h"
#include "Ranking2/Model/Cache/GlobalRankingData.h"
#include "Ranking2/Model/Cache/GlobalRankingReceivedReward.h"
#include "Ranking2/Model/Cache/Subscribe.h"
#include "Ranking2/Model/Cache/SubscribeUser.h"
#include "Ranking2/Model/Cache/SubscribeRankingModel.h"
#include "Ranking2/Model/Cache/SubscribeRankingScore.h"
#include "Ranking2/Model/Cache/SubscribeRankingData.h"
#include "Ranking2/Model/Cache/ClusterRankingModel.h"
#include "Ranking2/Model/Cache/ClusterRankingData.h"
#include "Ranking2/Model/Cache/ClusterRankingReceivedReward.h"
#include "Ranking2/Model/Cache/ClusterRankingScore.h"
#include "Ranking2/Model/Cache/IgnoreUser.h"
#include "Ranking2/Model/Cache/RankingReset.h"
#include "Ranking2/Model/Cache/ClusterRankingReceivedReward.h"
#include "Ranking2/Model/Cache/ClusterRankingScore.h"
#include "Ranking2/Model/Cache/GlobalRankingReceivedReward.h"
#include "Ranking2/Model/Cache/GlobalRankingScore.h"
#include "Ranking2/Model/Cache/SubscribeRankingData.h"
#include "Ranking2/Model/Cache/SubscribeRankingScore.h"
#include "Ranking2/Model/Cache/SubscribeUser.h"

#include "Core/Domain/Gs2.h"

namespace Gs2::Ranking2::Domain
{

    FGs2Ranking2Domain::FGs2Ranking2Domain(
        const Core::Domain::FGs2Ptr& Gs2
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Client(MakeShared<Gs2::Ranking2::FGs2Ranking2RestClient>(Gs2->RestSession)),
        ParentKey("ranking2")
    {
    }

    FGs2Ranking2Domain::FGs2Ranking2Domain(
        const FGs2Ranking2Domain& From
    ):
        Gs2(From.Gs2),
        Client(From.Client),
        ParentKey(From.ParentKey)
    {

    }

    FGs2Ranking2Domain::FCreateNamespaceTask::FCreateNamespaceTask(
        const TSharedPtr<FGs2Ranking2Domain>& Self,
        const Request::FCreateNamespaceRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGs2Ranking2Domain::FCreateNamespaceTask::FCreateNamespaceTask(
        const FCreateNamespaceTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Ranking2Domain::FCreateNamespaceTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Ranking2::Domain::Model::FNamespaceDomain>> Result
    )
    {
        const auto Future = Self->Client->CreateNamespace(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

            if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
            {


        Gs2::Ranking2::Model::Cache::FNamespaceCache::Put(
            Self->Gs2->Cache,

            ResultModel->GetItem()->GetName(),
            TOptional<int32>(),
            ResultModel->GetItem()
        );
            }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = MakeShared<Gs2::Ranking2::Domain::Model::FNamespaceDomain>(
            Self->Gs2,
            Self,
            ResultModel->GetItem()->GetName()
        );
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Ranking2Domain::FCreateNamespaceTask>> FGs2Ranking2Domain::CreateNamespace(
        Request::FCreateNamespaceRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCreateNamespaceTask>>(this->AsShared(), Request);
    }

    FGs2Ranking2Domain::FDumpUserDataTask::FDumpUserDataTask(
        const TSharedPtr<FGs2Ranking2Domain>& Self,
        const Request::FDumpUserDataByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGs2Ranking2Domain::FDumpUserDataTask::FDumpUserDataTask(
        const FDumpUserDataTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Ranking2Domain::FDumpUserDataTask::Action(
        TSharedPtr<TSharedPtr<FGs2Ranking2Domain>> Result
    )
    {
        const auto Future = Self->Client->DumpUserDataByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Ranking2Domain::FDumpUserDataTask>> FGs2Ranking2Domain::DumpUserData(
        Request::FDumpUserDataByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDumpUserDataTask>>(this->AsShared(), Request);
    }

    FGs2Ranking2Domain::FCheckDumpUserDataTask::FCheckDumpUserDataTask(
        const TSharedPtr<FGs2Ranking2Domain>& Self,
        const Request::FCheckDumpUserDataByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGs2Ranking2Domain::FCheckDumpUserDataTask::FCheckDumpUserDataTask(
        const FCheckDumpUserDataTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Ranking2Domain::FCheckDumpUserDataTask::Action(
        TSharedPtr<TSharedPtr<FGs2Ranking2Domain>> Result
    )
    {
        const auto Future = Self->Client->CheckDumpUserDataByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetUrl().IsSet())
            {
                Self->Url = Domain->Url = ResultModel->GetUrl();
            }
        }
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Ranking2Domain::FCheckDumpUserDataTask>> FGs2Ranking2Domain::CheckDumpUserData(
        Request::FCheckDumpUserDataByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCheckDumpUserDataTask>>(this->AsShared(), Request);
    }

    FGs2Ranking2Domain::FCleanUserDataTask::FCleanUserDataTask(
        const TSharedPtr<FGs2Ranking2Domain>& Self,
        const Request::FCleanUserDataByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGs2Ranking2Domain::FCleanUserDataTask::FCleanUserDataTask(
        const FCleanUserDataTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Ranking2Domain::FCleanUserDataTask::Action(
        TSharedPtr<TSharedPtr<FGs2Ranking2Domain>> Result
    )
    {
        const auto Future = Self->Client->CleanUserDataByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Ranking2Domain::FCleanUserDataTask>> FGs2Ranking2Domain::CleanUserData(
        Request::FCleanUserDataByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCleanUserDataTask>>(this->AsShared(), Request);
    }

    FGs2Ranking2Domain::FCheckCleanUserDataTask::FCheckCleanUserDataTask(
        const TSharedPtr<FGs2Ranking2Domain>& Self,
        const Request::FCheckCleanUserDataByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGs2Ranking2Domain::FCheckCleanUserDataTask::FCheckCleanUserDataTask(
        const FCheckCleanUserDataTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Ranking2Domain::FCheckCleanUserDataTask::Action(
        TSharedPtr<TSharedPtr<FGs2Ranking2Domain>> Result
    )
    {
        const auto Future = Self->Client->CheckCleanUserDataByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Ranking2Domain::FCheckCleanUserDataTask>> FGs2Ranking2Domain::CheckCleanUserData(
        Request::FCheckCleanUserDataByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCheckCleanUserDataTask>>(this->AsShared(), Request);
    }

    FGs2Ranking2Domain::FPrepareImportUserDataTask::FPrepareImportUserDataTask(
        const TSharedPtr<FGs2Ranking2Domain>& Self,
        const Request::FPrepareImportUserDataByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGs2Ranking2Domain::FPrepareImportUserDataTask::FPrepareImportUserDataTask(
        const FPrepareImportUserDataTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Ranking2Domain::FPrepareImportUserDataTask::Action(
        TSharedPtr<TSharedPtr<FGs2Ranking2Domain>> Result
    )
    {
        const auto Future = Self->Client->PrepareImportUserDataByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetUploadToken().IsSet())
            {
                Self->UploadToken = Domain->UploadToken = ResultModel->GetUploadToken();
            }
            if (ResultModel->GetUploadUrl().IsSet())
            {
                Self->UploadUrl = Domain->UploadUrl = ResultModel->GetUploadUrl();
            }
        }
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Ranking2Domain::FPrepareImportUserDataTask>> FGs2Ranking2Domain::PrepareImportUserData(
        Request::FPrepareImportUserDataByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FPrepareImportUserDataTask>>(this->AsShared(), Request);
    }

    FGs2Ranking2Domain::FImportUserDataTask::FImportUserDataTask(
        const TSharedPtr<FGs2Ranking2Domain>& Self,
        const Request::FImportUserDataByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGs2Ranking2Domain::FImportUserDataTask::FImportUserDataTask(
        const FImportUserDataTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Ranking2Domain::FImportUserDataTask::Action(
        TSharedPtr<TSharedPtr<FGs2Ranking2Domain>> Result
    )
    {
        const auto Future = Self->Client->ImportUserDataByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Ranking2Domain::FImportUserDataTask>> FGs2Ranking2Domain::ImportUserData(
        Request::FImportUserDataByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FImportUserDataTask>>(this->AsShared(), Request);
    }

    FGs2Ranking2Domain::FCheckImportUserDataTask::FCheckImportUserDataTask(
        const TSharedPtr<FGs2Ranking2Domain>& Self,
        const Request::FCheckImportUserDataByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FGs2Ranking2Domain::FCheckImportUserDataTask::FCheckImportUserDataTask(
        const FCheckImportUserDataTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FGs2Ranking2Domain::FCheckImportUserDataTask::Action(
        TSharedPtr<TSharedPtr<FGs2Ranking2Domain>> Result
    )
    {
        const auto Future = Self->Client->CheckImportUserDataByUserId(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetUrl().IsSet())
            {
                Self->Url = Domain->Url = ResultModel->GetUrl();
            }
        }
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FGs2Ranking2Domain::FCheckImportUserDataTask>> FGs2Ranking2Domain::CheckImportUserData(
        Request::FCheckImportUserDataByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCheckImportUserDataTask>>(this->AsShared(), Request);
    }

    Gs2::Ranking2::Domain::Iterator::FDescribeNamespacesIteratorPtr FGs2Ranking2Domain::Namespaces(
        const TOptional<FString> NamePrefix
    ) const
    {
        return MakeShared<Gs2::Ranking2::Domain::Iterator::FDescribeNamespacesIterator>(
            Gs2,
            Client,
            NamePrefix
        );
    }

    Gs2::Core::Domain::CallbackID FGs2Ranking2Domain::SubscribeNamespaces(
    TFunction<void()> Callback
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::Ranking2::Model::FNamespace::TypeName,
            Gs2::Ranking2::Model::Cache::FNamespaceCache::CreateCacheParentKey(
                TOptional<int32>()
            ),
            Callback,
            Callback
        );
    }
    void FGs2Ranking2Domain::UnsubscribeNamespaces(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::Ranking2::Model::FNamespace::TypeName,
            Gs2::Ranking2::Model::Cache::FNamespaceCache::CreateCacheParentKey(
                TOptional<int32>()
            ),
            CallbackID
        );
    }
    class FGs2Ranking2Domain::FCollectNamespacesTask : public Gs2::Core::Util::TGs2Future<TArray<Gs2::Ranking2::Model::FNamespacePtr>>, public TSharedFromThis<FCollectNamespacesTask>
    {
        const TSharedPtr<FGs2Ranking2Domain> Self;
        const TFunction<void(TArray<Gs2::Ranking2::Model::FNamespacePtr>)> OnCollected;
    const TOptional<FString> QueryNamePrefix;
    public:
        explicit FCollectNamespacesTask(const TSharedPtr<FGs2Ranking2Domain>& Self, TFunction<void(TArray<Gs2::Ranking2::Model::FNamespacePtr>)> OnCollected,const TOptional<FString> NamePrefix) : Self(Self), OnCollected(OnCollected), QueryNamePrefix(NamePrefix) {}
        FCollectNamespacesTask(const FCollectNamespacesTask& From) : TGs2Future(From), Self(From.Self), OnCollected(From.OnCollected), QueryNamePrefix(From.QueryNamePrefix) {}
        virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<TArray<Gs2::Ranking2::Model::FNamespacePtr>>> Result) override
        {
            TArray<Gs2::Ranking2::Model::FNamespacePtr> Items;
            auto Iterator = Self->Namespaces(QueryNamePrefix)->begin();
            while (Iterator.HasNext())
            {
                if (Iterator.IsError()) return Iterator.Error();
                if (Iterator.IsCurrentValid()) Items.Add(Iterator.Current());
                ++Iterator;
            }
            if (Iterator.IsError()) return Iterator.Error();
            *Result = MakeShared<TArray<Gs2::Ranking2::Model::FNamespacePtr>>(Items);
            if (OnCollected) OnCollected(Items);
            return nullptr;
        }
    };

    Gs2::Core::Domain::CallbackID FGs2Ranking2Domain::SubscribeNamespaces(
        TFunction<void(TArray<Gs2::Ranking2::Model::FNamespacePtr>)> Callback,const TOptional<FString> NamePrefix
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = this->Gs2;
        const auto QueryNamePrefix = NamePrefix;
        const auto Parent = Gs2::Ranking2::Model::Cache::FNamespaceCache::CreateCacheParentKey(
        TOptional<int32>()
    );
        return Gs2->Cache->ListSubscribeTyped(
            Gs2::Ranking2::Model::FNamespace::TypeName,
            Parent,
            [Callback, WeakGs2](const TArray<FGs2ObjectPtr>& Values)
            {
                if (!WeakGs2.Pin().IsValid()) return;
                TArray<Gs2::Ranking2::Model::FNamespacePtr> TypedValues;
                for (const auto& Value : Values) if (Value.IsValid()) TypedValues.Add(StaticCastSharedPtr<Gs2::Ranking2::Model::FNamespace>(Value));
                Callback(TypedValues);
            },
            [WeakGs2, Callback, QueryNamePrefix]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid()) return;
                const auto Domain = MakeShared<FGs2Ranking2Domain>(Owner);
                const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectNamespacesTask>>(Domain, Callback, QueryNamePrefix);
                Task->StartBackgroundTask();
            }
        );
    }

    void FGs2Ranking2Domain::InvalidateNamespaces(const TOptional<FString> NamePrefix)
    {
        Gs2->Cache->ClearListCache(
            Gs2::Ranking2::Model::FNamespace::TypeName,
            Gs2::Ranking2::Model::Cache::FNamespaceCache::CreateCacheParentKey(
        TOptional<int32>()
    )
        );
    }

    FGs2Ranking2Domain::FSubscribeNamespacesWithInitialCallTask::FSubscribeNamespacesWithInitialCallTask(const TSharedPtr<FGs2Ranking2Domain>& Self, TFunction<void(TArray<Gs2::Ranking2::Model::FNamespacePtr>)> Callback,const TOptional<FString> NamePrefix) : Self(Self), Callback(Callback), QueryNamePrefix(NamePrefix) {}
    FGs2Ranking2Domain::FSubscribeNamespacesWithInitialCallTask::FSubscribeNamespacesWithInitialCallTask(const FSubscribeNamespacesWithInitialCallTask& From) : TGs2Future(From), Self(From.Self), Callback(From.Callback), QueryNamePrefix(From.QueryNamePrefix) {}
    Gs2::Core::Model::FGs2ErrorPtr FGs2Ranking2Domain::FSubscribeNamespacesWithInitialCallTask::Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result)
    {
        const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectNamespacesTask>>(Self, TFunction<void(TArray<Gs2::Ranking2::Model::FNamespacePtr>)>(), QueryNamePrefix);
        Task->StartSynchronousTask(); Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Values = Task->GetTask().Result();
        const auto CallbackId = Self->SubscribeNamespaces(Callback, QueryNamePrefix);
        Callback(*Values); *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }
    TSharedPtr<FAsyncTask<FGs2Ranking2Domain::FSubscribeNamespacesWithInitialCallTask>> FGs2Ranking2Domain::SubscribeNamespacesWithInitialCall(TFunction<void(TArray<Gs2::Ranking2::Model::FNamespacePtr>)> Callback,const TOptional<FString> NamePrefix)
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeNamespacesWithInitialCallTask>>(this->AsShared(), Callback, NamePrefix);
    }

    TSharedPtr<Gs2::Ranking2::Domain::Model::FNamespaceDomain> FGs2Ranking2Domain::Namespace(
        const FString NamespaceName
    )
    {
        return MakeShared<Gs2::Ranking2::Domain::Model::FNamespaceDomain>(
            Gs2,
            AsShared(),
            NamespaceName == TEXT("") ? TOptional<FString>() : TOptional<FString>(NamespaceName)
        );
    }

    void FGs2Ranking2Domain::UpdateCacheFromStampSheet(
        const FString Method,
        const FString Request,
        const FString Result,
        const TOptional<int32> TimeOffset
    ) {
        if (Method == "DeleteGlobalRankingReceivedRewardByUserId") {
            TSharedPtr<FJsonObject> RequestModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Request);
                !FJsonSerializer::Deserialize(JsonReader, RequestModelJson))
            {
                return;
            }
            TSharedPtr<FJsonObject> ResultModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Result);
                !FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
            {
                return;
            }
            const auto RequestModel = Gs2::Ranking2::Request::FDeleteGlobalRankingReceivedRewardByUserIdRequest::FromJson(RequestModelJson);
            const auto ResultModel = Gs2::Ranking2::Result::FDeleteGlobalRankingReceivedRewardByUserIdResult::FromJson(ResultModelJson);

                      if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
                          {
                            return;
                            }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
                          {
                            return;
                            }
                      Gs2::Ranking2::Model::Cache::FGlobalRankingReceivedRewardCache::Delete(
                    Gs2->Cache,

                    RequestModel->GetNamespaceName(),
                    ResultModel->GetItem()->GetRankingName(),
                    RequestModel->GetSeason().Get(int64{}),
                    (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
                    TimeOffset
                );

        }
        if (Method == "DeleteClusterRankingReceivedRewardByUserId") {
            TSharedPtr<FJsonObject> RequestModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Request);
                !FJsonSerializer::Deserialize(JsonReader, RequestModelJson))
            {
                return;
            }
            TSharedPtr<FJsonObject> ResultModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Result);
                !FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
            {
                return;
            }
            const auto RequestModel = Gs2::Ranking2::Request::FDeleteClusterRankingReceivedRewardByUserIdRequest::FromJson(RequestModelJson);
            const auto ResultModel = Gs2::Ranking2::Result::FDeleteClusterRankingReceivedRewardByUserIdResult::FromJson(ResultModelJson);

                      if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
                          {
                            return;
                            }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
                          {
                            return;
                            }
                      Gs2::Ranking2::Model::Cache::FClusterRankingReceivedRewardCache::Delete(
                    Gs2->Cache,

                    RequestModel->GetNamespaceName(),
                    ResultModel->GetItem()->GetRankingName(),
                    ResultModel->GetItem()->GetClusterName(),
                    RequestModel->GetSeason().Get(int64{}),
                    (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
                    TimeOffset
                );

        }
    }

    TOptional<FString> FGs2Ranking2Domain::PutUserData(
        const TOptional<FString> NamespaceName,
        const TOptional<FString> UserId,
        const TOptional<int32> TimeOffset,
        const FString Kind,
        const FString Payload
    ) {
        TSharedPtr<FJsonObject> PayloadJson;
        if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Payload);
            !FJsonSerializer::Deserialize(JsonReader, PayloadJson) || !PayloadJson.IsValid())
        {
            return TOptional<FString>();
        }
        if (Kind == "clusterRankingReceivedReward") {
            const auto Item = Gs2::Ranking2::Model::FClusterRankingReceivedReward::FromJson(PayloadJson);
            if (!Item.IsValid()) return TOptional<FString>();
            const auto ParentKey = Gs2::Ranking2::Model::Cache::FClusterRankingReceivedRewardCache::PutUserData(
                Gs2->Cache,
                NamespaceName,
                UserId,
                TimeOffset,
                Item
            );
            return ParentKey.IsEmpty() ? TOptional<FString>() : TOptional<FString>(ParentKey);
        }
        if (Kind == "clusterRankingScore") {
            const auto Item = Gs2::Ranking2::Model::FClusterRankingScore::FromJson(PayloadJson);
            if (!Item.IsValid()) return TOptional<FString>();
            const auto ParentKey = Gs2::Ranking2::Model::Cache::FClusterRankingScoreCache::PutUserData(
                Gs2->Cache,
                NamespaceName,
                UserId,
                TimeOffset,
                Item
            );
            return ParentKey.IsEmpty() ? TOptional<FString>() : TOptional<FString>(ParentKey);
        }
        if (Kind == "globalRankingReceivedReward") {
            const auto Item = Gs2::Ranking2::Model::FGlobalRankingReceivedReward::FromJson(PayloadJson);
            if (!Item.IsValid()) return TOptional<FString>();
            const auto ParentKey = Gs2::Ranking2::Model::Cache::FGlobalRankingReceivedRewardCache::PutUserData(
                Gs2->Cache,
                NamespaceName,
                UserId,
                TimeOffset,
                Item
            );
            return ParentKey.IsEmpty() ? TOptional<FString>() : TOptional<FString>(ParentKey);
        }
        if (Kind == "globalRankingScore") {
            const auto Item = Gs2::Ranking2::Model::FGlobalRankingScore::FromJson(PayloadJson);
            if (!Item.IsValid()) return TOptional<FString>();
            const auto ParentKey = Gs2::Ranking2::Model::Cache::FGlobalRankingScoreCache::PutUserData(
                Gs2->Cache,
                NamespaceName,
                UserId,
                TimeOffset,
                Item
            );
            return ParentKey.IsEmpty() ? TOptional<FString>() : TOptional<FString>(ParentKey);
        }
        if (Kind == "subscribeRankingData") {
            const auto Item = Gs2::Ranking2::Model::FSubscribeRankingData::FromJson(PayloadJson);
            if (!Item.IsValid()) return TOptional<FString>();
            const auto ParentKey = Gs2::Ranking2::Model::Cache::FSubscribeRankingDataCache::PutUserData(
                Gs2->Cache,
                NamespaceName,
                UserId,
                TimeOffset,
                Item
            );
            return ParentKey.IsEmpty() ? TOptional<FString>() : TOptional<FString>(ParentKey);
        }
        if (Kind == "subscribeRankingScore") {
            const auto Item = Gs2::Ranking2::Model::FSubscribeRankingScore::FromJson(PayloadJson);
            if (!Item.IsValid()) return TOptional<FString>();
            const auto ParentKey = Gs2::Ranking2::Model::Cache::FSubscribeRankingScoreCache::PutUserData(
                Gs2->Cache,
                NamespaceName,
                UserId,
                TimeOffset,
                Item
            );
            return ParentKey.IsEmpty() ? TOptional<FString>() : TOptional<FString>(ParentKey);
        }
        if (Kind == "subscribeUser") {
            const auto Item = Gs2::Ranking2::Model::FSubscribeUser::FromJson(PayloadJson);
            if (!Item.IsValid()) return TOptional<FString>();
            const auto ParentKey = Gs2::Ranking2::Model::Cache::FSubscribeUserCache::PutUserData(
                Gs2->Cache,
                NamespaceName,
                UserId,
                TimeOffset,
                Item
            );
            return ParentKey.IsEmpty() ? TOptional<FString>() : TOptional<FString>(ParentKey);
        }
        return TOptional<FString>();
    }
    int32 FGs2Ranking2Domain::ReplaceMasterData(
        const FString& NamespaceName,
        const Gs2::Core::Domain::FMasterDataEntries& Entries
    ) {
        const FString ParentKeyPrefix = TEXT("ranking2:") + NamespaceName + TEXT(":");
        int32 Loaded = 0;
        // 読めないモデルが混ざった種別は、欠けた一覧を全件と見せないように空にして、今までどおり問い合わせさせる
        {
            TArray<Gs2::Core::Domain::FCacheDatabase::FListItem> Items;
            for (const auto& Entry : Entries)
            {
                if (Entry.Get<0>() != TEXT("globalRankingModel")) continue;
                const auto Item = Gs2::Ranking2::Model::FGlobalRankingModel::FromJson(Entry.Get<1>());
                if (!Item.IsValid())
                {
                    Items.Reset();
                    break;
                }
                Items.Add(Gs2::Ranking2::Model::Cache::FGlobalRankingModelCache::ToListItem(NamespaceName, Item));
            }
            Loaded += Gs2->Cache->ReplaceLists(Gs2::Ranking2::Model::FGlobalRankingModel::TypeName, ParentKeyPrefix, Items);
        }
        {
            TArray<Gs2::Core::Domain::FCacheDatabase::FListItem> Items;
            for (const auto& Entry : Entries)
            {
                if (Entry.Get<0>() != TEXT("clusterRankingModel")) continue;
                const auto Item = Gs2::Ranking2::Model::FClusterRankingModel::FromJson(Entry.Get<1>());
                if (!Item.IsValid())
                {
                    Items.Reset();
                    break;
                }
                Items.Add(Gs2::Ranking2::Model::Cache::FClusterRankingModelCache::ToListItem(NamespaceName, Item));
            }
            Loaded += Gs2->Cache->ReplaceLists(Gs2::Ranking2::Model::FClusterRankingModel::TypeName, ParentKeyPrefix, Items);
        }
        {
            TArray<Gs2::Core::Domain::FCacheDatabase::FListItem> Items;
            for (const auto& Entry : Entries)
            {
                if (Entry.Get<0>() != TEXT("subscribeRankingModel")) continue;
                const auto Item = Gs2::Ranking2::Model::FSubscribeRankingModel::FromJson(Entry.Get<1>());
                if (!Item.IsValid())
                {
                    Items.Reset();
                    break;
                }
                Items.Add(Gs2::Ranking2::Model::Cache::FSubscribeRankingModelCache::ToListItem(NamespaceName, Item));
            }
            Loaded += Gs2->Cache->ReplaceLists(Gs2::Ranking2::Model::FSubscribeRankingModel::TypeName, ParentKeyPrefix, Items);
        }
        return Loaded;
    }

    bool FGs2Ranking2Domain::SetListCached(
        const TOptional<int32> TimeOffset,
        const FString Kind,
        const FString ParentKey
    ) {
        if (Kind == "clusterRankingReceivedReward") {
            Gs2->Cache->SetListCached(Gs2::Ranking2::Model::FClusterRankingReceivedReward::TypeName, ParentKey);
            return true;
        }
        if (Kind == "clusterRankingScore") {
            Gs2->Cache->SetListCached(Gs2::Ranking2::Model::FClusterRankingScore::TypeName, ParentKey);
            return true;
        }
        if (Kind == "globalRankingReceivedReward") {
            Gs2->Cache->SetListCached(Gs2::Ranking2::Model::FGlobalRankingReceivedReward::TypeName, ParentKey);
            return true;
        }
        if (Kind == "globalRankingScore") {
            Gs2->Cache->SetListCached(Gs2::Ranking2::Model::FGlobalRankingScore::TypeName, ParentKey);
            return true;
        }
        if (Kind == "subscribeRankingData") {
            Gs2->Cache->SetListCached(Gs2::Ranking2::Model::FSubscribeRankingData::TypeName, ParentKey);
            return true;
        }
        if (Kind == "subscribeRankingScore") {
            Gs2->Cache->SetListCached(Gs2::Ranking2::Model::FSubscribeRankingScore::TypeName, ParentKey);
            return true;
        }
        if (Kind == "subscribeUser") {
            Gs2->Cache->SetListCached(Gs2::Ranking2::Model::FSubscribeUser::TypeName, ParentKey);
            return true;
        }
        return false;
    }

    void FGs2Ranking2Domain::UpdateCacheFromStampTask(
        const FString Method,
        const FString Request,
        const FString Result,
        const TOptional<int32> TimeOffset
    ) {
        if (Method == "CreateGlobalRankingReceivedRewardByUserId") {
            TSharedPtr<FJsonObject> RequestModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Request);
                !FJsonSerializer::Deserialize(JsonReader, RequestModelJson))
            {
                return;
            }
            TSharedPtr<FJsonObject> ResultModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Result);
                !FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
            {
                return;
            }
            const auto RequestModel = Gs2::Ranking2::Request::FCreateGlobalRankingReceivedRewardByUserIdRequest::FromJson(RequestModelJson);
            const auto ResultModel = Gs2::Ranking2::Result::FCreateGlobalRankingReceivedRewardByUserIdResult::FromJson(ResultModelJson);

                    if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
                    {

                if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
                    {
                      return;
                      }if (!ResultModel.IsValid() || !(ResultModel->GetItem()->GetUserId()).IsSet())
                    {
                      return;
                      }
                Gs2::Ranking2::Model::Cache::FGlobalRankingReceivedRewardCache::Put(
                    Gs2->Cache,

                    RequestModel->GetNamespaceName(),
                    ResultModel->GetItem()->GetRankingName(),
                    ResultModel->GetItem()->GetSeason().Get(int64{}),
                    ResultModel->GetItem()->GetUserId(),
                    TimeOffset,
                    ResultModel->GetItem()
                );
                    }

        }
        if (Method == "CreateClusterRankingReceivedRewardByUserId") {
            TSharedPtr<FJsonObject> RequestModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Request);
                !FJsonSerializer::Deserialize(JsonReader, RequestModelJson))
            {
                return;
            }
            TSharedPtr<FJsonObject> ResultModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Result);
                !FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
            {
                return;
            }
            const auto RequestModel = Gs2::Ranking2::Request::FCreateClusterRankingReceivedRewardByUserIdRequest::FromJson(RequestModelJson);
            const auto ResultModel = Gs2::Ranking2::Result::FCreateClusterRankingReceivedRewardByUserIdResult::FromJson(ResultModelJson);

                    if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
                    {

                if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
                    {
                      return;
                      }if (!ResultModel.IsValid() || !(ResultModel->GetItem()->GetUserId()).IsSet())
                    {
                      return;
                      }
                Gs2::Ranking2::Model::Cache::FClusterRankingReceivedRewardCache::Put(
                    Gs2->Cache,

                    RequestModel->GetNamespaceName(),
                    ResultModel->GetItem()->GetRankingName(),
                    ResultModel->GetItem()->GetClusterName(),
                    ResultModel->GetItem()->GetSeason().Get(int64{}),
                    ResultModel->GetItem()->GetUserId(),
                    TimeOffset,
                    ResultModel->GetItem()
                );
                    }

        }
        if (Method == "VerifyGlobalRankingScoreByUserId") {
            if (Result.IsEmpty())
            {
                return;
            }
            TSharedPtr<FJsonObject> RequestModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Request);
                !FJsonSerializer::Deserialize(JsonReader, RequestModelJson))
            {
                return;
            }
            TSharedPtr<FJsonObject> ResultModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Result);
                !FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
            {
                return;
            }
            const auto RequestModel = Gs2::Ranking2::Request::FVerifyGlobalRankingScoreByUserIdRequest::FromJson(RequestModelJson);
            const auto ResultModel = Gs2::Ranking2::Result::FVerifyGlobalRankingScoreByUserIdResult::FromJson(ResultModelJson);

                    if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
                    {

                if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
                    {
                      return;
                      }if (!ResultModel.IsValid() || !(ResultModel->GetItem()->GetUserId()).IsSet())
                    {
                      return;
                      }
                Gs2::Ranking2::Model::Cache::FGlobalRankingScoreCache::Put(
                    Gs2->Cache,

                    RequestModel->GetNamespaceName(),
                    ResultModel->GetItem()->GetRankingName(),
                    ResultModel->GetItem()->GetSeason().Get(int64{}),
                    ResultModel->GetItem()->GetUserId(),
                    TimeOffset,
                    ResultModel->GetItem()
                );
                    }

        }
        if (Method == "VerifyClusterRankingScoreByUserId") {
            if (Result.IsEmpty())
            {
                return;
            }
            TSharedPtr<FJsonObject> RequestModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Request);
                !FJsonSerializer::Deserialize(JsonReader, RequestModelJson))
            {
                return;
            }
            TSharedPtr<FJsonObject> ResultModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Result);
                !FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
            {
                return;
            }
            const auto RequestModel = Gs2::Ranking2::Request::FVerifyClusterRankingScoreByUserIdRequest::FromJson(RequestModelJson);
            const auto ResultModel = Gs2::Ranking2::Result::FVerifyClusterRankingScoreByUserIdResult::FromJson(ResultModelJson);

                    if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
                    {

                if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
                    {
                      return;
                      }if (!ResultModel.IsValid() || !(ResultModel->GetItem()->GetUserId()).IsSet())
                    {
                      return;
                      }
                Gs2::Ranking2::Model::Cache::FClusterRankingScoreCache::Put(
                    Gs2->Cache,

                    RequestModel->GetNamespaceName(),
                    ResultModel->GetItem()->GetRankingName(),
                    ResultModel->GetItem()->GetClusterName(),
                    ResultModel->GetItem()->GetSeason().Get(int64{}),
                    ResultModel->GetItem()->GetUserId(),
                    TimeOffset,
                    ResultModel->GetItem()
                );
                    }

        }
        if (Method == "VerifySubscribeRankingScoreByUserId") {
            if (Result.IsEmpty())
            {
                return;
            }
            TSharedPtr<FJsonObject> RequestModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Request);
                !FJsonSerializer::Deserialize(JsonReader, RequestModelJson))
            {
                return;
            }
            TSharedPtr<FJsonObject> ResultModelJson;
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Result);
                !FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
            {
                return;
            }
            const auto RequestModel = Gs2::Ranking2::Request::FVerifySubscribeRankingScoreByUserIdRequest::FromJson(RequestModelJson);
            const auto ResultModel = Gs2::Ranking2::Result::FVerifySubscribeRankingScoreByUserIdResult::FromJson(ResultModelJson);

                    if (ResultModel.IsValid() && ResultModel->GetItem() != nullptr)
                    {

                if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
                    {
                      return;
                      }if (!ResultModel.IsValid() || !(ResultModel->GetItem()->GetUserId()).IsSet())
                    {
                      return;
                      }
                Gs2::Ranking2::Model::Cache::FSubscribeRankingScoreCache::Put(
                    Gs2->Cache,

                    RequestModel->GetNamespaceName(),
                    ResultModel->GetItem()->GetRankingName(),
                    ResultModel->GetItem()->GetSeason().Get(int64{}),
                    ResultModel->GetItem()->GetUserId(),
                    TimeOffset,
                    ResultModel->GetItem()
                );
                    }

        }
    }

    void FGs2Ranking2Domain::UpdateCacheFromJobResult(
        const FString Method,
        const Gs2::JobQueue::Model::FJobPtr Job,
        const Gs2::JobQueue::Model::FJobResultBodyPtr Result,
        const TOptional<int32> TimeOffset
    ) {
        if (Method == "delete_global_ranking_received_reward_by_user_id") {
            TSharedPtr<FJsonObject> RequestModelJson;
            if (!Job->GetArgs().IsSet())
            {
                return;
            }
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(*Job->GetArgs());
                !FJsonSerializer::Deserialize(JsonReader, RequestModelJson))
            {
                return;
            }
            TSharedPtr<FJsonObject> ResultModelJson;
            if (!Result->GetResult().IsSet())
            {
                return;
            }
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(*Result->GetResult());
                !FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
            {
                return;
            }
            const auto RequestModel = Gs2::Ranking2::Request::FDeleteGlobalRankingReceivedRewardByUserIdRequest::FromJson(RequestModelJson);
            const auto ResultModel = Gs2::Ranking2::Result::FDeleteGlobalRankingReceivedRewardByUserIdResult::FromJson(ResultModelJson);

                      if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
                          {
                            return;
                            }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
                          {
                            return;
                            }
                      Gs2::Ranking2::Model::Cache::FGlobalRankingReceivedRewardCache::Delete(
                    Gs2->Cache,

                    RequestModel->GetNamespaceName(),
                    ResultModel->GetItem()->GetRankingName(),
                    RequestModel->GetSeason().Get(int64{}),
                    (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
                    TimeOffset
                );

        }
        if (Method == "delete_cluster_ranking_received_reward_by_user_id") {
            TSharedPtr<FJsonObject> RequestModelJson;
            if (!Job->GetArgs().IsSet())
            {
                return;
            }
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(*Job->GetArgs());
                !FJsonSerializer::Deserialize(JsonReader, RequestModelJson))
            {
                return;
            }
            TSharedPtr<FJsonObject> ResultModelJson;
            if (!Result->GetResult().IsSet())
            {
                return;
            }
            if (const TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(*Result->GetResult());
                !FJsonSerializer::Deserialize(JsonReader, ResultModelJson))
            {
                return;
            }
            const auto RequestModel = Gs2::Ranking2::Request::FDeleteClusterRankingReceivedRewardByUserIdRequest::FromJson(RequestModelJson);
            const auto ResultModel = Gs2::Ranking2::Result::FDeleteClusterRankingReceivedRewardByUserIdResult::FromJson(ResultModelJson);

                      if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
                          {
                            return;
                            }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
                          {
                            return;
                            }
                      Gs2::Ranking2::Model::Cache::FClusterRankingReceivedRewardCache::Delete(
                    Gs2->Cache,

                    RequestModel->GetNamespaceName(),
                    ResultModel->GetItem()->GetRankingName(),
                    ResultModel->GetItem()->GetClusterName(),
                    RequestModel->GetSeason().Get(int64{}),
                    (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
                    TimeOffset
                );

        }
    }

    void FGs2Ranking2Domain::HandleNotification(
        const FString Action,
        const FString Payload
    ) {
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif
