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

#include "GlobalCounter/Domain/Model/User.h"
#include "GlobalCounter/Domain/Model/Namespace.h"
#include "GlobalCounter/Domain/Model/Counter.h"
#include "GlobalCounter/Domain/Model/Contribution.h"
#include "GlobalCounter/Domain/Model/ContributionAccessToken.h"
#include "GlobalCounter/Domain/Model/ReceivedReward.h"
#include "GlobalCounter/Domain/Model/ReceivedRewardAccessToken.h"
#include "GlobalCounter/Domain/Model/CounterModelMaster.h"
#include "GlobalCounter/Domain/Model/CurrentCounterMaster.h"
#include "GlobalCounter/Domain/Model/CounterModel.h"
#include "GlobalCounter/Domain/Model/User.h"
#include "GlobalCounter/Domain/Model/UserAccessToken.h"
#include "GlobalCounter/Model/Cache/Contribution.h"
#include "GlobalCounter/Model/Cache/ReceivedReward.h"
#include "GlobalCounter/Model/Cache/CounterModel.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionDomain.h"

namespace Gs2::GlobalCounter::Domain::Model
{

    FUserDomain::FUserDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const TOptional<FString> UserId
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::GlobalCounter::FGs2GlobalCounterRestClient>(Gs2->RestSession)),
        NamespaceName(NamespaceName),
        UserId(UserId),
        ParentKey(Gs2::GlobalCounter::Domain::Model::FNamespaceDomain::CreateCacheParentKey(
            NamespaceName,
            "User"
        ))
    {
    }

    FUserDomain::FUserDomain(
        const FUserDomain& From
    ):
        Gs2(From.Gs2),
        Service(From.Service),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        UserId(From.UserId),
        ParentKey(From.ParentKey)
    {

    }

    FUserDomain::FIncreaseTask::FIncreaseTask(
        const TSharedPtr<FUserDomain>& Self,
        const Request::FIncreaseByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FUserDomain::FIncreaseTask::FIncreaseTask(
        const FIncreaseTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FUserDomain::FIncreaseTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->IncreaseByUserId(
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

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::GlobalCounter::Model::Cache::FContributionCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
            ResultModel->GetItem()->GetCounterName(),
            ResultModel->GetItem()->GetTargetId(),
            ResultModel->GetItem()->GetSeason().Get(int64{}),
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
        auto Domain = MakeShared<Gs2::GlobalCounter::Domain::Model::FContributionDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            ResultModel->GetItem()->GetCounterName(),
            ResultModel->GetItem()->GetTargetId(),
            ResultModel->GetItem()->GetSeason()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FUserDomain::FIncreaseTask>> FUserDomain::Increase(
        Request::FIncreaseByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FIncreaseTask>>(this->AsShared(), Request);
    }

    FUserDomain::FCountUpTask::FCountUpTask(
        const TSharedPtr<FUserDomain>& Self,
        const Request::FCountUpByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FUserDomain::FCountUpTask::FCountUpTask(
        const FCountUpTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FUserDomain::FCountUpTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->CountUpByUserId(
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

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::GlobalCounter::Model::Cache::FContributionCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
            ResultModel->GetItem()->GetCounterName(),
            ResultModel->GetItem()->GetTargetId(),
            ResultModel->GetItem()->GetSeason().Get(int64{}),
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
        auto Domain = MakeShared<Gs2::GlobalCounter::Domain::Model::FContributionDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            ResultModel->GetItem()->GetCounterName(),
            ResultModel->GetItem()->GetTargetId(),
            ResultModel->GetItem()->GetSeason()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FUserDomain::FCountUpTask>> FUserDomain::CountUp(
        Request::FCountUpByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCountUpTask>>(this->AsShared(), Request);
    }

    FUserDomain::FDecreaseTask::FDecreaseTask(
        const TSharedPtr<FUserDomain>& Self,
        const Request::FDecreaseByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FUserDomain::FDecreaseTask::FDecreaseTask(
        const FDecreaseTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FUserDomain::FDecreaseTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->DecreaseByUserId(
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

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::GlobalCounter::Model::Cache::FContributionCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
            ResultModel->GetItem()->GetCounterName(),
            ResultModel->GetItem()->GetTargetId(),
            ResultModel->GetItem()->GetSeason().Get(int64{}),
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
        auto Domain = MakeShared<Gs2::GlobalCounter::Domain::Model::FContributionDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            ResultModel->GetItem()->GetCounterName(),
            ResultModel->GetItem()->GetTargetId(),
            ResultModel->GetItem()->GetSeason()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FUserDomain::FDecreaseTask>> FUserDomain::Decrease(
        Request::FDecreaseByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDecreaseTask>>(this->AsShared(), Request);
    }

    FUserDomain::FVerifyContributionTask::FVerifyContributionTask(
        const TSharedPtr<FUserDomain>& Self,
        const Request::FVerifyContributionByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FUserDomain::FVerifyContributionTask::FVerifyContributionTask(
        const FVerifyContributionTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FUserDomain::FVerifyContributionTask::Action(
        TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->VerifyContributionByUserId(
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

        if (!ResultModel.IsValid() || !ResultModel->GetItem().IsValid())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("result.item"), TEXT("result.item is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }if (!ResultModel.IsValid() || !((ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>())).IsSet())
            {
              const auto Details = MakeShared<TArray<TSharedPtr<Gs2::Core::Model::FGs2ErrorDetail>>>();
                Details->Add(MakeShared<Gs2::Core::Model::FGs2ErrorDetail>(TEXT("userId"), TEXT("userId is invalid."), TEXT("invalid_response")));
                return MakeShared<Gs2::Core::Model::FUnknownError>(Details);
              }
        Gs2::GlobalCounter::Model::Cache::FContributionCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            (ResultModel.IsValid() && ResultModel->GetItem().IsValid() ? ResultModel->GetItem()->GetUserId() : TOptional<FString>()),
            ResultModel->GetItem()->GetCounterName(),
            ResultModel->GetItem()->GetTargetId(),
            ResultModel->GetItem()->GetSeason().Get(int64{}),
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
        auto Domain = MakeShared<Gs2::GlobalCounter::Domain::Model::FContributionDomain>(
            Self->Gs2,
            Self->Service,
            Request->GetNamespaceName(),
            ResultModel->GetItem()->GetUserId(),
            ResultModel->GetItem()->GetCounterName(),
            ResultModel->GetItem()->GetTargetId(),
            ResultModel->GetItem()->GetSeason()
        );

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FUserDomain::FVerifyContributionTask>> FUserDomain::VerifyContribution(
        Request::FVerifyContributionByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FVerifyContributionTask>>(this->AsShared(), Request);
    }

    FUserDomain::FReceiveRewardTask::FReceiveRewardTask(
        const TSharedPtr<FUserDomain>& Self,
        const Request::FReceiveRewardByUserIdRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FUserDomain::FReceiveRewardTask::FReceiveRewardTask(
        const FReceiveRewardTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FUserDomain::FReceiveRewardTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Core::Domain::FTransactionDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithUserId(Self->UserId);
        const auto Future = Self->Client->ReceiveRewardByUserId(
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


        Gs2::GlobalCounter::Model::Cache::FCounterModelCache::Put(
            Self->Gs2->Cache,

            Request->GetNamespaceName(),
            Request->GetCounterName(),
            TOptional<int32>(),
            ResultModel->GetItem()
        );
            }
        const auto Transaction = Gs2::Core::Domain::Internal::FTransactionDomainFactory::ToTransaction(
            Self->Gs2,
            *Self->UserId,
            ResultModel->GetAutoRunStampSheet().IsSet() ? *ResultModel->GetAutoRunStampSheet() : false,
            ResultModel->GetTransactionId().IsSet() ? *ResultModel->GetTransactionId() : FString(),
            ResultModel->GetStampSheet().IsSet() ? *ResultModel->GetStampSheet() : FString(),
            ResultModel->GetStampSheetEncryptionKeyId().IsSet() ? *ResultModel->GetStampSheetEncryptionKeyId() : FString(),
            ResultModel->GetAtomicCommit().IsSet() ? *ResultModel->GetAtomicCommit() : false,
            ResultModel->GetTransactionResult()
        );
        const auto Future3 = Transaction->Wait(true);
        Future3->StartSynchronousTask();
        if (Future3->GetTask().IsError())
        {
            return Future3->GetTask().Error();
        }
        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        *Result = Transaction;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FUserDomain::FReceiveRewardTask>> FUserDomain::ReceiveReward(
        Request::FReceiveRewardByUserIdRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FReceiveRewardTask>>(this->AsShared(), Request);
    }

    Gs2::GlobalCounter::Domain::Iterator::FDescribeContributionsByUserIdIteratorPtr FUserDomain::Contributions(
        const TOptional<FString> CounterName,
        const TOptional<FString> TimeOffsetToken
    ) const
    {
        return MakeShared<Gs2::GlobalCounter::Domain::Iterator::FDescribeContributionsByUserIdIterator>(
            Gs2,
            Client,
            NamespaceName,
            UserId,
            CounterName,
            TimeOffsetToken
        );
    }

    Gs2::Core::Domain::CallbackID FUserDomain::SubscribeContributions(
    TFunction<void()> Callback, const TOptional<FString> CounterName
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::GlobalCounter::Model::FContribution::TypeName,
            Gs2::GlobalCounter::Model::Cache::FContributionCache::CreateCacheParentKey(
                NamespaceName,
                UserId,
                TOptional<int32>()
            ),
            Callback,
            Callback
        );
    }
    void FUserDomain::UnsubscribeContributions(

        Gs2::Core::Domain::CallbackID CallbackID, const TOptional<FString> CounterName, const TOptional<FString> TimeOffsetToken
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::GlobalCounter::Model::FContribution::TypeName,
            Gs2::GlobalCounter::Model::Cache::FContributionCache::CreateCacheParentKey(
                NamespaceName,
                UserId,
                TOptional<int32>()
            ),
            CallbackID
        );
    }
    class FUserDomain::FCollectContributionsTask : public Gs2::Core::Util::TGs2Future<TArray<Gs2::GlobalCounter::Model::FContributionPtr>>, public TSharedFromThis<FCollectContributionsTask>
    {
        const TSharedPtr<FUserDomain> Self;
        const TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> OnCollected;
    const TOptional<FString> QueryCounterName;const TOptional<FString> QueryTimeOffsetToken;
    public:
        explicit FCollectContributionsTask(const TSharedPtr<FUserDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> OnCollected,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken) : Self(Self), OnCollected(OnCollected), QueryCounterName(CounterName), QueryTimeOffsetToken(TimeOffsetToken) {}
        FCollectContributionsTask(const FCollectContributionsTask& From) : TGs2Future(From), Self(From.Self), OnCollected(From.OnCollected), QueryCounterName(From.QueryCounterName), QueryTimeOffsetToken(From.QueryTimeOffsetToken) {}
        virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<TArray<Gs2::GlobalCounter::Model::FContributionPtr>>> Result) override
        {
            TArray<Gs2::GlobalCounter::Model::FContributionPtr> Items;
            auto Iterator = Self->Contributions(QueryCounterName, QueryTimeOffsetToken)->begin();
            while (Iterator.HasNext())
            {
                if (Iterator.IsError()) return Iterator.Error();
                if (Iterator.IsCurrentValid()) Items.Add(Iterator.Current());
                ++Iterator;
            }
            if (Iterator.IsError()) return Iterator.Error();
            *Result = MakeShared<TArray<Gs2::GlobalCounter::Model::FContributionPtr>>(Items);
            if (OnCollected) OnCollected(Items);
            return nullptr;
        }
    };

    Gs2::Core::Domain::CallbackID FUserDomain::SubscribeContributions(
        TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = this->Gs2;
        const TWeakPtr<GlobalCounter::Domain::FGs2GlobalCounterDomain> WeakService = this->Service;
        const auto QueryNamespaceName = NamespaceName;
        const auto QueryUserId = UserId;
        const auto QueryCounterName = CounterName;
        const auto QueryTimeOffsetToken = TimeOffsetToken;
        const auto Parent = Gs2::GlobalCounter::Model::Cache::FContributionCache::CreateCacheParentKey(
        NamespaceName,
        UserId,
        TOptional<int32>()
    );
        return Gs2->Cache->ListSubscribeTyped(
            Gs2::GlobalCounter::Model::FContribution::TypeName,
            Parent,
            [Callback, WeakGs2](const TArray<FGs2ObjectPtr>& Values)
            {
                if (!WeakGs2.Pin().IsValid()) return;
                TArray<Gs2::GlobalCounter::Model::FContributionPtr> TypedValues;
                for (const auto& Value : Values) if (Value.IsValid()) TypedValues.Add(StaticCastSharedPtr<Gs2::GlobalCounter::Model::FContribution>(Value));
                Callback(TypedValues);
            },
            [WeakGs2, WeakService, Callback, QueryNamespaceName, QueryUserId, QueryCounterName, QueryTimeOffsetToken]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid()) return;
                const auto Domain = MakeShared<FUserDomain>(Owner, WeakService.Pin(), QueryNamespaceName, QueryUserId);
                const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectContributionsTask>>(Domain, Callback, QueryCounterName, QueryTimeOffsetToken);
                Task->StartBackgroundTask();
            }
        );
    }

    void FUserDomain::InvalidateContributions(const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken)
    {
        Gs2->Cache->ClearListCache(
            Gs2::GlobalCounter::Model::FContribution::TypeName,
            Gs2::GlobalCounter::Model::Cache::FContributionCache::CreateCacheParentKey(
        NamespaceName,
        UserId,
        TOptional<int32>()
    )
        );
    }

    FUserDomain::FSubscribeContributionsWithInitialCallTask::FSubscribeContributionsWithInitialCallTask(const TSharedPtr<FUserDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken) : Self(Self), Callback(Callback), QueryCounterName(CounterName), QueryTimeOffsetToken(TimeOffsetToken) {}
    FUserDomain::FSubscribeContributionsWithInitialCallTask::FSubscribeContributionsWithInitialCallTask(const FSubscribeContributionsWithInitialCallTask& From) : TGs2Future(From), Self(From.Self), Callback(From.Callback), QueryCounterName(From.QueryCounterName), QueryTimeOffsetToken(From.QueryTimeOffsetToken) {}
    Gs2::Core::Model::FGs2ErrorPtr FUserDomain::FSubscribeContributionsWithInitialCallTask::Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result)
    {
        const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectContributionsTask>>(Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)>(), QueryCounterName, QueryTimeOffsetToken);
        Task->StartSynchronousTask(); Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Values = Task->GetTask().Result();
        const auto CallbackId = Self->SubscribeContributions(Callback, QueryCounterName, QueryTimeOffsetToken);
        Callback(*Values); *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }
    TSharedPtr<FAsyncTask<FUserDomain::FSubscribeContributionsWithInitialCallTask>> FUserDomain::SubscribeContributionsWithInitialCall(TFunction<void(TArray<Gs2::GlobalCounter::Model::FContributionPtr>)> Callback,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken)
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeContributionsWithInitialCallTask>>(this->AsShared(), Callback, CounterName, TimeOffsetToken);
    }

    TSharedPtr<Gs2::GlobalCounter::Domain::Model::FContributionDomain> FUserDomain::Contribution(
        const FString CounterName,
        const FString TargetId,
        const int64 Season
    )
    {
        return MakeShared<Gs2::GlobalCounter::Domain::Model::FContributionDomain>(
            Gs2,
            Service,
            NamespaceName,
            UserId,
            CounterName == TEXT("") ? TOptional<FString>() : TOptional<FString>(CounterName),
            TargetId == TEXT("") ? TOptional<FString>() : TOptional<FString>(TargetId),
            Season
        );
    }

    Gs2::GlobalCounter::Domain::Iterator::FDescribeReceivedRewardsByUserIdIteratorPtr FUserDomain::ReceivedRewards(
        const TOptional<FString> CounterName,
        const TOptional<FString> TimeOffsetToken
    ) const
    {
        return MakeShared<Gs2::GlobalCounter::Domain::Iterator::FDescribeReceivedRewardsByUserIdIterator>(
            Gs2,
            Client,
            NamespaceName,
            UserId,
            CounterName,
            TimeOffsetToken
        );
    }

    Gs2::Core::Domain::CallbackID FUserDomain::SubscribeReceivedRewards(
    TFunction<void()> Callback, const TOptional<FString> CounterName
    )
    {
        return Gs2->Cache->ListSubscribe(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(
                NamespaceName,
                UserId,
                TOptional<int32>()
            ),
            Callback,
            Callback
        );
    }
    void FUserDomain::UnsubscribeReceivedRewards(

        Gs2::Core::Domain::CallbackID CallbackID, const TOptional<FString> CounterName, const TOptional<FString> TimeOffsetToken
    )
    {
        Gs2->Cache->ListUnsubscribe(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(
                NamespaceName,
                UserId,
                TOptional<int32>()
            ),
            CallbackID
        );
    }
    class FUserDomain::FCollectReceivedRewardsTask : public Gs2::Core::Util::TGs2Future<TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>>, public TSharedFromThis<FCollectReceivedRewardsTask>
    {
        const TSharedPtr<FUserDomain> Self;
        const TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> OnCollected;
    const TOptional<FString> QueryCounterName;const TOptional<FString> QueryTimeOffsetToken;
    public:
        explicit FCollectReceivedRewardsTask(const TSharedPtr<FUserDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> OnCollected,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken) : Self(Self), OnCollected(OnCollected), QueryCounterName(CounterName), QueryTimeOffsetToken(TimeOffsetToken) {}
        FCollectReceivedRewardsTask(const FCollectReceivedRewardsTask& From) : TGs2Future(From), Self(From.Self), OnCollected(From.OnCollected), QueryCounterName(From.QueryCounterName), QueryTimeOffsetToken(From.QueryTimeOffsetToken) {}
        virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>>> Result) override
        {
            TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr> Items;
            auto Iterator = Self->ReceivedRewards(QueryCounterName, QueryTimeOffsetToken)->begin();
            while (Iterator.HasNext())
            {
                if (Iterator.IsError()) return Iterator.Error();
                if (Iterator.IsCurrentValid()) Items.Add(Iterator.Current());
                ++Iterator;
            }
            if (Iterator.IsError()) return Iterator.Error();
            *Result = MakeShared<TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>>(Items);
            if (OnCollected) OnCollected(Items);
            return nullptr;
        }
    };

    Gs2::Core::Domain::CallbackID FUserDomain::SubscribeReceivedRewards(
        TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken
    )
    {
        const TWeakPtr<Gs2::Core::Domain::FGs2> WeakGs2 = this->Gs2;
        const TWeakPtr<GlobalCounter::Domain::FGs2GlobalCounterDomain> WeakService = this->Service;
        const auto QueryNamespaceName = NamespaceName;
        const auto QueryUserId = UserId;
        const auto QueryCounterName = CounterName;
        const auto QueryTimeOffsetToken = TimeOffsetToken;
        const auto Parent = Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(
        NamespaceName,
        UserId,
        TOptional<int32>()
    );
        return Gs2->Cache->ListSubscribeTyped(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            Parent,
            [Callback, WeakGs2](const TArray<FGs2ObjectPtr>& Values)
            {
                if (!WeakGs2.Pin().IsValid()) return;
                TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr> TypedValues;
                for (const auto& Value : Values) if (Value.IsValid()) TypedValues.Add(StaticCastSharedPtr<Gs2::GlobalCounter::Model::FReceivedReward>(Value));
                Callback(TypedValues);
            },
            [WeakGs2, WeakService, Callback, QueryNamespaceName, QueryUserId, QueryCounterName, QueryTimeOffsetToken]()
            {
                const auto Owner = WeakGs2.Pin();
                if (!Owner.IsValid()) return;
                const auto Domain = MakeShared<FUserDomain>(Owner, WeakService.Pin(), QueryNamespaceName, QueryUserId);
                const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectReceivedRewardsTask>>(Domain, Callback, QueryCounterName, QueryTimeOffsetToken);
                Task->StartBackgroundTask();
            }
        );
    }

    void FUserDomain::InvalidateReceivedRewards(const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken)
    {
        Gs2->Cache->ClearListCache(
            Gs2::GlobalCounter::Model::FReceivedReward::TypeName,
            Gs2::GlobalCounter::Model::Cache::FReceivedRewardCache::CreateCacheParentKey(
        NamespaceName,
        UserId,
        TOptional<int32>()
    )
        );
    }

    FUserDomain::FSubscribeReceivedRewardsWithInitialCallTask::FSubscribeReceivedRewardsWithInitialCallTask(const TSharedPtr<FUserDomain>& Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken) : Self(Self), Callback(Callback), QueryCounterName(CounterName), QueryTimeOffsetToken(TimeOffsetToken) {}
    FUserDomain::FSubscribeReceivedRewardsWithInitialCallTask::FSubscribeReceivedRewardsWithInitialCallTask(const FSubscribeReceivedRewardsWithInitialCallTask& From) : TGs2Future(From), Self(From.Self), Callback(From.Callback), QueryCounterName(From.QueryCounterName), QueryTimeOffsetToken(From.QueryTimeOffsetToken) {}
    Gs2::Core::Model::FGs2ErrorPtr FUserDomain::FSubscribeReceivedRewardsWithInitialCallTask::Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result)
    {
        const auto Task = Gs2::Core::Util::New<FAsyncTask<FCollectReceivedRewardsTask>>(Self, TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)>(), QueryCounterName, QueryTimeOffsetToken);
        Task->StartSynchronousTask(); Task->EnsureCompletion();
        if (Task->GetTask().IsError()) return Task->GetTask().Error();
        const auto Values = Task->GetTask().Result();
        const auto CallbackId = Self->SubscribeReceivedRewards(Callback, QueryCounterName, QueryTimeOffsetToken);
        Callback(*Values); *Result = MakeShared<Gs2::Core::Domain::CallbackID>(CallbackId);
        return nullptr;
    }
    TSharedPtr<FAsyncTask<FUserDomain::FSubscribeReceivedRewardsWithInitialCallTask>> FUserDomain::SubscribeReceivedRewardsWithInitialCall(TFunction<void(TArray<Gs2::GlobalCounter::Model::FReceivedRewardPtr>)> Callback,const TOptional<FString> CounterName,const TOptional<FString> TimeOffsetToken)
    {
        return Gs2::Core::Util::New<FAsyncTask<FSubscribeReceivedRewardsWithInitialCallTask>>(this->AsShared(), Callback, CounterName, TimeOffsetToken);
    }

    TSharedPtr<Gs2::GlobalCounter::Domain::Model::FReceivedRewardDomain> FUserDomain::ReceivedReward(
        const FString CounterName,
        const FString TargetId,
        const int64 Season
    )
    {
        return MakeShared<Gs2::GlobalCounter::Domain::Model::FReceivedRewardDomain>(
            Gs2,
            Service,
            NamespaceName,
            UserId,
            CounterName == TEXT("") ? TOptional<FString>() : TOptional<FString>(CounterName),
            TargetId == TEXT("") ? TOptional<FString>() : TOptional<FString>(TargetId),
            Season
        );
    }

    FString FUserDomain::CreateCacheParentKey(
        TOptional<FString> NamespaceName,
        TOptional<FString> UserId,
        FString ChildType
    )
    {
        return FString("") +
            (NamespaceName.IsSet() ? *NamespaceName : "null") + ":" +
            (UserId.IsSet() ? *UserId : "null") + ":" +
            ChildType;
    }

    FString FUserDomain::CreateCacheKey(
        TOptional<FString> UserId
    )
    {
        return FString("") +
            (UserId.IsSet() ? *UserId : "null");
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif
