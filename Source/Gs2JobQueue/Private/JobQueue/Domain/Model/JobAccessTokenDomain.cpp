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
 *
 * deny overwrite
 */

#if defined(_MSC_VER)
#pragma warning (push)
#pragma warning (disable: 4458) // Declaration hides class member
#elif defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wshadow" // declaration shadows a field of
#endif

#include "JobQueue/Domain/Model/JobAccessToken.h"
#include "JobQueue/Domain/Model/Job.h"
#include "JobQueue/Domain/Model/Namespace.h"
#include "JobQueue/Domain/Model/Job.h"
#include "JobQueue/Domain/Model/JobAccessToken.h"
#include "JobQueue/Domain/Model/JobResult.h"
#include "JobQueue/Domain/Model/JobResultAccessToken.h"
#include "JobQueue/Domain/Model/User.h"
#include "JobQueue/Domain/Model/UserAccessToken.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionAccessTokenDomain.h"
#include "JobQueue/Model/Cache/Job.h"

namespace Gs2::JobQueue::Domain::Model
{

    FJobAccessTokenDomain::FJobAccessTokenDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const JobQueue::Domain::FGs2JobQueueDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const TOptional<FString> JobName
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::JobQueue::FGs2JobQueueRestClient>(Gs2->RestSession)),
        AutoRun(TOptional<bool>()),
        IsLastJob(TOptional<bool>()),
        Item(nullptr),
        Result(nullptr),
        NeedRetry(TOptional<bool>()),
        NamespaceName(NamespaceName),
        AccessToken(AccessToken),
        JobName(JobName),
        ParentKey(Gs2::JobQueue::Model::Cache::FJobCache::CreateCacheParentKey(
            NamespaceName,
            UserId(),
            AccessToken.IsValid() ? AccessToken->GetTimeOffset() : TOptional<int32>()
        ))
    {
    }

    FJobAccessTokenDomain::FJobAccessTokenDomain(
        const FJobAccessTokenDomain& From
    ):
        Gs2(From.Gs2),
        Service(From.Service),
        Client(From.Client),
        AutoRun(From.AutoRun),
        IsLastJob(From.IsLastJob),
        Item(From.Item),
        Result(From.Result),
        NeedRetry(From.NeedRetry),
        NamespaceName(From.NamespaceName),
        AccessToken(From.AccessToken),
        JobName(From.JobName),
        ParentKey(From.ParentKey)
    {

    }

    FJobAccessTokenDomain::FDeleteTask::FDeleteTask(
        const TSharedPtr<FJobAccessTokenDomain>& Self,
        const Request::FDeleteJobRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FJobAccessTokenDomain::FDeleteTask::FDeleteTask(
        const FDeleteTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FJobAccessTokenDomain::FDeleteTask::Action(
        TSharedPtr<TSharedPtr<Gs2::JobQueue::Domain::Model::FJobAccessTokenDomain>> Result
    )
    {
        Request
            ->WithContextStack(Self->Gs2->DefaultContextStack)
            ->WithNamespaceName(Self->NamespaceName)
            ->WithAccessToken(Self->AccessToken->GetToken())
            ->WithJobName(Self->JobName);
        const auto Future = Self->Client->DeleteJob(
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
            Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        auto Domain = Self;

        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FJobAccessTokenDomain::FDeleteTask>> FJobAccessTokenDomain::Delete(
        Request::FDeleteJobRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteTask>>(this->AsShared(), Request);
    }

    TSharedPtr<Gs2::JobQueue::Domain::Model::FJobResultAccessTokenDomain> FJobAccessTokenDomain::JobResult(
        const TOptional<int32> TryNumber
    )
    {
        return MakeShared<Gs2::JobQueue::Domain::Model::FJobResultAccessTokenDomain>(
            Gs2,
            Service,
            NamespaceName,
            AccessToken,
            JobName,
            TryNumber
        );
    }

    FString FJobAccessTokenDomain::CreateCacheParentKey(
        TOptional<FString> NamespaceName,
        TOptional<FString> UserId,
        TOptional<FString> JobName,
        FString ChildType
    )
    {
        return FString("") +
            (NamespaceName.IsSet() ? *NamespaceName : "null") + ":" +
            (UserId.IsSet() ? *UserId : "null") + ":" +
            (JobName.IsSet() ? *JobName : "null") + ":" +
            ChildType;
    }

    FString FJobAccessTokenDomain::CreateCacheKey(
        TOptional<FString> JobName
    )
    {
        return FString("") +
            (JobName.IsSet() ? *JobName : "null");
    }

    FJobAccessTokenDomain::FModelTask::FModelTask(
        const TSharedPtr<FJobAccessTokenDomain> Self
    ): Self(Self)
    {

    }

    FJobAccessTokenDomain::FModelTask::FModelTask(
        const FModelTask& From
    ): TGs2Future(From), Self(From.Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FJobAccessTokenDomain::FModelTask::Action(
        TSharedPtr<TSharedPtr<Gs2::JobQueue::Model::FJob>> Result
    )
    {
        const FString CacheKey = Gs2::JobQueue::Domain::Model::FJobDomain::CreateCacheKey(
            Self->JobName
        );
        return Self->Gs2->Cache->ExecuteWithKeyLock(
            Gs2::JobQueue::Model::FJob::TypeName,
            Self->ParentKey,
            CacheKey,
            [this, Result, CacheKey]() -> Gs2::Core::Model::FGs2ErrorPtr
            {
                // ReSharper disable once CppLocalVariableMayBeConst
                TSharedPtr<Gs2::JobQueue::Model::FJob> Value;
                auto bCacheHit = Self->Gs2->Cache->TryGet<Gs2::JobQueue::Model::FJob>(
                    Self->ParentKey,
                    CacheKey,
                    &Value
                );
                *Result = Value;

                return nullptr;
            }
        );
    }

    TSharedPtr<FAsyncTask<FJobAccessTokenDomain::FModelTask>> FJobAccessTokenDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FJobAccessTokenDomain::FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FJobAccessTokenDomain::Subscribe(
        TFunction<void(Gs2::JobQueue::Model::FJobPtr)> Callback
    )
    {
        return Gs2->Cache->Subscribe(
            Gs2::JobQueue::Model::FJob::TypeName,
            ParentKey,
            Gs2::JobQueue::Domain::Model::FJobDomain::CreateCacheKey(
                JobName
            ),
            [Callback](TSharedPtr<FGs2Object> obj)
            {
                Callback(StaticCastSharedPtr<Gs2::JobQueue::Model::FJob>(obj));
            }
        );
    }

    void FJobAccessTokenDomain::Unsubscribe(
        Gs2::Core::Domain::CallbackID CallbackID
    )
    {
        Gs2->Cache->Unsubscribe(
            Gs2::JobQueue::Model::FJob::TypeName,
            ParentKey,
            Gs2::JobQueue::Domain::Model::FJobDomain::CreateCacheKey(
                JobName
            ),
            CallbackID
        );
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif
