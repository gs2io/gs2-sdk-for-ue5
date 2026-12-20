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

    class GS2GLOBALCOUNTER_API FCounterModelDomain:
        public TSharedFromThis<FCounterModelDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr Service;
        const Gs2::GlobalCounter::FGs2GlobalCounterRestClientPtr Client;

        public:
        TOptional<FString> NamespaceName;
        TOptional<FString> CounterName;
    private:

        FString ParentKey;

    public:

        FCounterModelDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> CounterName
            // ReSharper disable once CppMemberInitializersOrder
        );

        FCounterModelDomain(
            const FCounterModelDomain& From
        );



        class GS2GLOBALCOUNTER_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Model::FCounterModel>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FCounterModelDomain> Self;
            const Request::FGetCounterModelRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FCounterModelDomain>& Self,
                const Request::FGetCounterModelRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FCounterModel>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetCounterModelRequestPtr Request
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> CounterName,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> CounterName
        );

        class GS2GLOBALCOUNTER_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Model::FCounterModel>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FCounterModelDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FCounterModelDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FCounterModel>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::GlobalCounter::Model::FCounterModelPtr)> Callback
        );

        class GS2GLOBALCOUNTER_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FCounterModelDomain> Self;
            const TFunction<void(Gs2::GlobalCounter::Model::FCounterModelPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FCounterModelDomain>& Self,
                TFunction<void(Gs2::GlobalCounter::Model::FCounterModelPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::GlobalCounter::Model::FCounterModelPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FCounterModelDomain> FCounterModelDomainPtr;
}
