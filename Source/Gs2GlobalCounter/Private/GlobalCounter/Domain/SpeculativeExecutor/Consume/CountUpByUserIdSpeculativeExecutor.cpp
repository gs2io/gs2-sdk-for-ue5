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
 * deny overwrite
 */

#if defined(_MSC_VER)
#pragma warning (push)
#pragma warning (disable: 4458) // Declaration hides class member
#elif defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wshadow" // declaration shadows a field of
#endif

#include "GlobalCounter/Domain/SpeculativeExecutor/Consume/CountUpByUserIdSpeculativeExecutor.h"
#include "GlobalCounter/Domain/Gs2GlobalCounter.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/SpeculativeExecutor/PreparedSpeculativeCommit.h"

namespace Gs2::GlobalCounter::Domain::SpeculativeExecutor
{

    FString FCountUpByUserIdSpeculativeExecutor::Action()
    {
        return FString("Gs2GlobalCounter:CountUpByUserId");
    }

    Gs2::Core::Model::FGs2ErrorPtr FCountUpByUserIdSpeculativeExecutor::Transform(
        const Gs2::Core::Domain::FGs2Ptr& Domain,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const Gs2::GlobalCounter::Request::FCountUpByUserIdRequestPtr& Request,
        Gs2::GlobalCounter::Model::FContributionPtr Item
    )
    {
        // TODO: Speculative execution not supported
        UE_LOG(Gs2Log, Warning, TEXT("Speculative execution not supported on this action: %s"), ToCStr(Action()))
        return nullptr;
    }

    FCountUpByUserIdSpeculativeExecutor::FCommitTask::FCommitTask(
        const Gs2::Core::Domain::FGs2Ptr& Domain,
        const Gs2::GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const Gs2::GlobalCounter::Request::FCountUpByUserIdRequestPtr& Request
    ):
        Domain(Domain),
        Service(Service),
        AccessToken(AccessToken),
        Request(Request)
    {

    }

    FCountUpByUserIdSpeculativeExecutor::FCommitTask::FCommitTask(
        const FCommitTask& From
    ):
        Domain(From.Domain),
        Service(From.Service),
        AccessToken(From.AccessToken),
        Request(From.Request)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FCountUpByUserIdSpeculativeExecutor::FCommitTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit>> Result
    )
    {
/* diff --- start
        const auto Future = Domain->GlobalCounter->Namespace(
                Request->GetNamespaceName().IsSet() ? *Request->GetNamespaceName() : FString("")
            )->AccessToken(
                AccessToken
            )->Model();
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        auto Item = Future->GetTask().Result();

        if (!Item.IsValid())
        {
            *Result = Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit::WrapLegacy(MakeShared<TFunction<void()>>([]()
            {
                return nullptr;
            }));
            return nullptr;
        }
        auto Err = Transform(Domain, AccessToken, Request, Item);
        if (Err != nullptr)
        {
            return Err;
        }

        const auto ParentKey = Model::FUserDomain::CreateCacheParentKey(
            Request->GetNamespaceName(),
            AccessToken->GetUserId(),
            FString("Contribution")
        );
        const auto Key = Model::FContributionDomain::CreateCacheKey(
            Request->GetCounterName(),
            Request->GetTargetId(),
            Request->GetSeason()
        );

        *Result = Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit::WrapLegacy(MakeShared<TFunction<void()>>([Domain = Domain, ParentKey, Key, Item]()
        {
            Domain->Cache->Put(
                GlobalCounter::Model::FContribution::TypeName,
                ParentKey,
                Key,
                Item,
                FDateTime::Now() + FTimespan::FromSeconds(10)
            );
            return nullptr;
        }));
 diff --- end */
/* diff +++ start */
        // The contribution is keyed by the current season, which the request does not carry
        // (the server decides it), so there is nothing for this player to prepare in the cache.
        *Result = Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit::WrapLegacy(MakeShared<TFunction<void()>>([]()
        {
            return nullptr;
        }));
/* diff +++ end */
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FCountUpByUserIdSpeculativeExecutor::FCommitTask>> FCountUpByUserIdSpeculativeExecutor::Execute(
        const Gs2::Core::Domain::FGs2Ptr& Domain,
        const Gs2::GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const Gs2::GlobalCounter::Request::FCountUpByUserIdRequestPtr& Request
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FCommitTask>>(Domain, Service, AccessToken, Request);
    }

    Gs2::GlobalCounter::Request::FCountUpByUserIdRequestPtr FCountUpByUserIdSpeculativeExecutor::Rate(
        const Gs2::GlobalCounter::Request::FCountUpByUserIdRequestPtr& Request,
        const double Rate
    )
    {
        if (Request->GetCountUpValue().IsSet())
        {
            Request->WithCountUpValue(*Request->GetCountUpValue() * Rate);
        }
        return Request;
    }

    Gs2::GlobalCounter::Request::FCountUpByUserIdRequestPtr FCountUpByUserIdSpeculativeExecutor::Rate(
        const Gs2::GlobalCounter::Request::FCountUpByUserIdRequestPtr& Request,
        TBigInt<1024, false> Rate
    )
    {
        if (Request->GetCountUpValue().IsSet())
        {
            Rate.Multiply(*Request->GetCountUpValue());
            Request->WithCountUpValue(Rate.ToInt());
        }
        return Request;
    }
}
