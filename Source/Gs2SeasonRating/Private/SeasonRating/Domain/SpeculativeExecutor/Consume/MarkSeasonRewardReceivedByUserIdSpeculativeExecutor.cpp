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

#include "SeasonRating/Domain/SpeculativeExecutor/Consume/MarkSeasonRewardReceivedByUserIdSpeculativeExecutor.h"
#include "SeasonRating/Domain/Gs2SeasonRating.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/SpeculativeExecutor/PreparedSpeculativeCommit.h"

namespace Gs2::SeasonRating::Domain::SpeculativeExecutor
{

    FString FMarkSeasonRewardReceivedByUserIdSpeculativeExecutor::Action()
    {
        return FString("Gs2SeasonRating:MarkSeasonRewardReceivedByUserId");
    }

    Gs2::Core::Model::FGs2ErrorPtr FMarkSeasonRewardReceivedByUserIdSpeculativeExecutor::Transform(
        const Gs2::Core::Domain::FGs2Ptr& Domain,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const Gs2::SeasonRating::Request::FMarkSeasonRewardReceivedByUserIdRequestPtr& Request,
        Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr Item
    )
    {
        // TODO: Speculative execution not supported
        UE_LOG(Gs2Log, Warning, TEXT("Speculative execution not supported on this action: %s"), ToCStr(Action()))
        return nullptr;
    }

    FMarkSeasonRewardReceivedByUserIdSpeculativeExecutor::FCommitTask::FCommitTask(
        const Gs2::Core::Domain::FGs2Ptr& Domain,
        const Gs2::SeasonRating::Domain::FGs2SeasonRatingDomainPtr& Service,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const Gs2::SeasonRating::Request::FMarkSeasonRewardReceivedByUserIdRequestPtr& Request
    ):
        Domain(Domain),
        Service(Service),
        AccessToken(AccessToken),
        Request(Request)
    {

    }

    FMarkSeasonRewardReceivedByUserIdSpeculativeExecutor::FCommitTask::FCommitTask(
        const FCommitTask& From
    ):
        Domain(From.Domain),
        Service(From.Service),
        AccessToken(From.AccessToken),
        Request(From.Request)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FMarkSeasonRewardReceivedByUserIdSpeculativeExecutor::FCommitTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit>> Result
    )
    {
        const auto Future = Domain->SeasonRating->Namespace(
                Request->GetNamespaceName().IsSet() ? *Request->GetNamespaceName() : FString("")
            )->AccessToken(
                AccessToken
            )->ReceivedSeasonReward(
                Request->GetSeasonName().IsSet() ? *Request->GetSeasonName() : FString("")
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
            FString("ReceivedSeasonReward")
        );
        const auto Key = Model::FReceivedSeasonRewardDomain::CreateCacheKey(
            Request->GetSeasonName()
        );

        *Result = Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit::WrapLegacy(MakeShared<TFunction<void()>>([Domain = Domain, ParentKey, Key, Item]()
        {
            Domain->Cache->Put(
                SeasonRating::Model::FReceivedSeasonReward::TypeName,
                ParentKey,
                Key,
                Item,
                FDateTime::Now() + FTimespan::FromSeconds(10)
            );
            return nullptr;
        }));
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FMarkSeasonRewardReceivedByUserIdSpeculativeExecutor::FCommitTask>> FMarkSeasonRewardReceivedByUserIdSpeculativeExecutor::Execute(
        const Gs2::Core::Domain::FGs2Ptr& Domain,
        const Gs2::SeasonRating::Domain::FGs2SeasonRatingDomainPtr& Service,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const Gs2::SeasonRating::Request::FMarkSeasonRewardReceivedByUserIdRequestPtr& Request
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FCommitTask>>(Domain, Service, AccessToken, Request);
    }

    Gs2::SeasonRating::Request::FMarkSeasonRewardReceivedByUserIdRequestPtr FMarkSeasonRewardReceivedByUserIdSpeculativeExecutor::Rate(
        const Gs2::SeasonRating::Request::FMarkSeasonRewardReceivedByUserIdRequestPtr& Request,
        const double Rate
    )
    {
        return Request;
    }

    Gs2::SeasonRating::Request::FMarkSeasonRewardReceivedByUserIdRequestPtr FMarkSeasonRewardReceivedByUserIdSpeculativeExecutor::Rate(
        const Gs2::SeasonRating::Request::FMarkSeasonRewardReceivedByUserIdRequestPtr& Request,
        TBigInt<1024, false> Rate
    )
    {
        return Request;
    }
}
