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

// ReSharper disable CppUnusedIncludeDirective

#pragma once

#include "Core/Domain/Gs2Core.h"
#include "Core/Model/AcquireAction.h"
#include "Core/Model/ConsumeAction.h"
#include "Core/Model/VerifyAction.h"
#include "GlobalCounter/Model/Contribution.h"
#include "GlobalCounter/Request/VerifyContributionByUserIdRequest.h"
#include "Math/BigInt.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::Core::Domain::SpeculativeExecutor
{
    class FPreparedSpeculativeCommit;
}

namespace Gs2::GlobalCounter::Domain
{
    class FGs2GlobalCounterDomain;
    typedef TSharedPtr<FGs2GlobalCounterDomain> FGs2GlobalCounterDomainPtr;
}

namespace Gs2::GlobalCounter::Domain::SpeculativeExecutor
{

    class GS2GLOBALCOUNTER_API FVerifyContributionByUserIdSpeculativeExecutor
    {
        static Gs2::Core::Model::FGs2ErrorPtr Transform(
            const Gs2::Core::Domain::FGs2Ptr& Domain,
            const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
            const Gs2::GlobalCounter::Request::FVerifyContributionByUserIdRequestPtr& Request,
            Gs2::GlobalCounter::Model::FContributionPtr Item
        );

    public:

        static FString Action();

        class FCommitTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit>,
            public TSharedFromThis<FCommitTask>
        {
            const Gs2::Core::Domain::FGs2Ptr Domain;
            const Gs2::GlobalCounter::Domain::FGs2GlobalCounterDomainPtr Service;
            const Gs2::Auth::Model::FAccessTokenPtr AccessToken;
            const Gs2::GlobalCounter::Request::FVerifyContributionByUserIdRequestPtr Request;

        public:
            GS2GLOBALCOUNTER_API explicit FCommitTask(
                const Gs2::Core::Domain::FGs2Ptr& Domain,
                const Gs2::GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
                const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
                const Gs2::GlobalCounter::Request::FVerifyContributionByUserIdRequestPtr& Request
            );

            GS2GLOBALCOUNTER_API FCommitTask(
                const FCommitTask& From
            );

            GS2GLOBALCOUNTER_API virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::SpeculativeExecutor::FPreparedSpeculativeCommit>> Result
            ) override;
        };
        friend FCommitTask;

        static TSharedPtr<FAsyncTask<FCommitTask>> Execute(
            const Gs2::Core::Domain::FGs2Ptr& Domain,
            const Gs2::GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
            const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
            const Gs2::GlobalCounter::Request::FVerifyContributionByUserIdRequestPtr& Request
        );

        static Gs2::GlobalCounter::Request::FVerifyContributionByUserIdRequestPtr Rate(
            const Gs2::GlobalCounter::Request::FVerifyContributionByUserIdRequestPtr& Request,
            const double Rate
        );

        static Gs2::GlobalCounter::Request::FVerifyContributionByUserIdRequestPtr Rate(
            const Gs2::GlobalCounter::Request::FVerifyContributionByUserIdRequestPtr& Request,
            TBigInt<1024, false> Rate
        );
    };
}
