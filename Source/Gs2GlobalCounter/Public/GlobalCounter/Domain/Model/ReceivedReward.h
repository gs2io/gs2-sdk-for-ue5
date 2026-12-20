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
#include "Auth/Gs2Auth.h"
#include "GlobalCounter/Domain/Iterator/DescribeNamespacesIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeContributionsIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeContributionsByUserIdIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeReceivedRewardsIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeReceivedRewardsByUserIdIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeCounterModelMastersIterator.h"
#include "GlobalCounter/Domain/Iterator/DescribeCounterModelsIterator.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::GlobalCounter::Domain
{
    class FGs2GlobalCounterDomain;
    typedef TSharedPtr<FGs2GlobalCounterDomain> FGs2GlobalCounterDomainPtr;
}

namespace Gs2::GlobalCounter::Domain::Model
{
    class FNamespaceDomain;
    class FCounterDomain;
    class FContributionDomain;
    class FContributionAccessTokenDomain;
    class FReceivedRewardDomain;
    class FReceivedRewardAccessTokenDomain;
    class FCounterModelMasterDomain;
    class FCurrentCounterMasterDomain;
    class FCounterModelDomain;
    class FUserDomain;
    class FUserAccessTokenDomain;

    class GS2GLOBALCOUNTER_API FReceivedRewardDomain:
        public TSharedFromThis<FReceivedRewardDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr Service;
        const Gs2::GlobalCounter::FGs2GlobalCounterRestClientPtr Client;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::GlobalCounter::Model::FAcquireAction>>> AcquireActions;
        TSharedPtr<TArray<TSharedPtr<Gs2::GlobalCounter::Model::FAcquireAction>>> GetAcquireActions() const
        {
            return AcquireActions;
        }
        TOptional<FString> NamespaceName;
        TOptional<FString> UserId;
        TOptional<FString> CounterName;
        TOptional<FString> TargetId;
        TOptional<int64> Season;
    private:

        FString ParentKey;

    public:

        FReceivedRewardDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> UserId,
            const TOptional<FString> CounterName,
            const TOptional<FString> TargetId,
            const TOptional<int64> Season
            // ReSharper disable once CppMemberInitializersOrder
        );

        FReceivedRewardDomain(
            const FReceivedRewardDomain& From
        );



        class GS2GLOBALCOUNTER_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Model::FReceivedReward>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FReceivedRewardDomain> Self;
            const Request::FGetReceivedRewardByUserIdRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FReceivedRewardDomain>& Self,
                const Request::FGetReceivedRewardByUserIdRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FReceivedReward>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetReceivedRewardByUserIdRequestPtr Request
        );



        class GS2GLOBALCOUNTER_API FMarkReceivedTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Domain::Model::FReceivedRewardDomain>,
            public TSharedFromThis<FMarkReceivedTask>
        {
            const TSharedPtr<FReceivedRewardDomain> Self;
            const Request::FMarkReceivedByUserIdRequestPtr Request;
        public:
            explicit FMarkReceivedTask(
                const TSharedPtr<FReceivedRewardDomain>& Self,
                const Request::FMarkReceivedByUserIdRequestPtr Request
            );

            FMarkReceivedTask(
                const FMarkReceivedTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FReceivedRewardDomain>> Result
            ) override;
        };
        friend FMarkReceivedTask;

        TSharedPtr<FAsyncTask<FMarkReceivedTask>> MarkReceived(
            Request::FMarkReceivedByUserIdRequestPtr Request
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> UserId,
            TOptional<FString> CounterName,
            TOptional<FString> TargetId,
            TOptional<int64> Season,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> CounterName,
            TOptional<FString> TargetId,
            TOptional<int64> Season
        );

        class GS2GLOBALCOUNTER_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Model::FReceivedReward>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FReceivedRewardDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FReceivedRewardDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FReceivedReward>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::GlobalCounter::Model::FReceivedRewardPtr)> Callback
        );

        class GS2GLOBALCOUNTER_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FReceivedRewardDomain> Self;
            const TFunction<void(Gs2::GlobalCounter::Model::FReceivedRewardPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FReceivedRewardDomain>& Self,
                TFunction<void(Gs2::GlobalCounter::Model::FReceivedRewardPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::GlobalCounter::Model::FReceivedRewardPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FReceivedRewardDomain> FReceivedRewardDomainPtr;
}
