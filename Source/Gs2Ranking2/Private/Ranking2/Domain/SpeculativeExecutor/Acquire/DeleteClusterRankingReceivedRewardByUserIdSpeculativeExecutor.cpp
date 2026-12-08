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

#include "Ranking2/Domain/SpeculativeExecutor/Acquire/DeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor.h"
#include "Ranking2/Domain/Gs2Ranking2.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/SpeculativeExecutor/PreparedSpeculativeCommit.h"

namespace Gs2::Ranking2::Domain::SpeculativeExecutor
{

    FString FDeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor::Action()
    {
        return FString("Gs2Ranking2:DeleteClusterRankingReceivedRewardByUserId");
    }

    Gs2::Core::Model::FGs2ErrorPtr FDeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor::Transform(
        const Gs2::Core::Domain::FGs2Ptr& Domain,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const Gs2::Ranking2::Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr& Request,
        Gs2::Ranking2::Model::FClusterRankingReceivedRewardPtr Item
    )
    {
        // TODO: Speculative execution not supported
        UE_LOG(Gs2Log, Warning, TEXT("Speculative execution not supported on this action: %s"), ToCStr(Action()))
        return nullptr;
    }

    FDeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor::FCommitTask::FCommitTask(
        const Gs2::Core::Domain::FGs2Ptr& Domain,
        const Gs2::Ranking2::Domain::FGs2Ranking2DomainPtr& Service,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const Gs2::Ranking2::Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr& Request
    ):
        Domain(Domain),
        Service(Service),
        AccessToken(AccessToken),
        Request(Request)
    {

    }

    FDeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor::FCommitTask::FCommitTask(
        const FCommitTask& From
    ):
        Domain(From.Domain),
        Service(From.Service),
        AccessToken(From.AccessToken),
        Request(From.Request)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FDeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor::FCommitTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit>> Result
    )
    {
        // 投機的には実行しない（対象のモデルやドメインの形が生成の前提と合わないため）
        *Result = Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit::WrapLegacy(MakeShared<TFunction<void()>>([]()
        {
            return nullptr;
        }));
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FDeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor::FCommitTask>> FDeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor::Execute(
        const Gs2::Core::Domain::FGs2Ptr& Domain,
        const Gs2::Ranking2::Domain::FGs2Ranking2DomainPtr& Service,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
        const Gs2::Ranking2::Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr& Request
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FCommitTask>>(Domain, Service, AccessToken, Request);
    }

    Gs2::Ranking2::Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr FDeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor::Rate(
        const Gs2::Ranking2::Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr& Request,
        const double Rate
    )
    {
        return Request;
    }

    Gs2::Ranking2::Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr FDeleteClusterRankingReceivedRewardByUserIdSpeculativeExecutor::Rate(
        const Gs2::Ranking2::Request::FDeleteClusterRankingReceivedRewardByUserIdRequestPtr& Request,
        TBigInt<1024, false> Rate
    )
    {
        return Request;
    }
}
