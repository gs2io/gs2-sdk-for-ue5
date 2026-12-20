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

    class GS2GLOBALCOUNTER_API FCurrentCounterMasterDomain:
        public TSharedFromThis<FCurrentCounterMasterDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr Service;
        const Gs2::GlobalCounter::FGs2GlobalCounterRestClientPtr Client;

        public:
        TOptional<FString> UploadToken;
        TOptional<FString> UploadUrl;
        TOptional<FString> GetUploadToken() const
        {
            return UploadToken;
        }
        TOptional<FString> GetUploadUrl() const
        {
            return UploadUrl;
        }
        TOptional<FString> NamespaceName;
    private:

        FString ParentKey;

    public:

        FCurrentCounterMasterDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Service,
            const TOptional<FString> NamespaceName
            // ReSharper disable once CppMemberInitializersOrder
        );

        FCurrentCounterMasterDomain(
            const FCurrentCounterMasterDomain& From
        );



        class GS2GLOBALCOUNTER_API FExportMasterTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Domain::Model::FCurrentCounterMasterDomain>,
            public TSharedFromThis<FExportMasterTask>
        {
            const TSharedPtr<FCurrentCounterMasterDomain> Self;
            const Request::FExportMasterRequestPtr Request;
        public:
            explicit FExportMasterTask(
                const TSharedPtr<FCurrentCounterMasterDomain>& Self,
                const Request::FExportMasterRequestPtr Request
            );

            FExportMasterTask(
                const FExportMasterTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FCurrentCounterMasterDomain>> Result
            ) override;
        };
        friend FExportMasterTask;

        TSharedPtr<FAsyncTask<FExportMasterTask>> ExportMaster(
            Request::FExportMasterRequestPtr Request
        );



        class GS2GLOBALCOUNTER_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Model::FCurrentCounterMaster>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FCurrentCounterMasterDomain> Self;
            const Request::FGetCurrentCounterMasterRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FCurrentCounterMasterDomain>& Self,
                const Request::FGetCurrentCounterMasterRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FCurrentCounterMaster>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetCurrentCounterMasterRequestPtr Request
        );



        class GS2GLOBALCOUNTER_API FPreUpdateTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Domain::Model::FCurrentCounterMasterDomain>,
            public TSharedFromThis<FPreUpdateTask>
        {
            const TSharedPtr<FCurrentCounterMasterDomain> Self;
            const Request::FPreUpdateCurrentCounterMasterRequestPtr Request;
        public:
            explicit FPreUpdateTask(
                const TSharedPtr<FCurrentCounterMasterDomain>& Self,
                const Request::FPreUpdateCurrentCounterMasterRequestPtr Request
            );

            FPreUpdateTask(
                const FPreUpdateTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FCurrentCounterMasterDomain>> Result
            ) override;
        };
        friend FPreUpdateTask;

        TSharedPtr<FAsyncTask<FPreUpdateTask>> PreUpdate(
            Request::FPreUpdateCurrentCounterMasterRequestPtr Request
        );



        class GS2GLOBALCOUNTER_API FUpdateTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Domain::Model::FCurrentCounterMasterDomain>,
            public TSharedFromThis<FUpdateTask>
        {
            const TSharedPtr<FCurrentCounterMasterDomain> Self;
            const Request::FUpdateCurrentCounterMasterRequestPtr Request;
        public:
            explicit FUpdateTask(
                const TSharedPtr<FCurrentCounterMasterDomain>& Self,
                const Request::FUpdateCurrentCounterMasterRequestPtr Request
            );

            FUpdateTask(
                const FUpdateTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FCurrentCounterMasterDomain>> Result
            ) override;
        };
        friend FUpdateTask;

        TSharedPtr<FAsyncTask<FUpdateTask>> Update(
            Request::FUpdateCurrentCounterMasterRequestPtr Request
        );



        class GS2GLOBALCOUNTER_API FUpdateFromGitHubTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Domain::Model::FCurrentCounterMasterDomain>,
            public TSharedFromThis<FUpdateFromGitHubTask>
        {
            const TSharedPtr<FCurrentCounterMasterDomain> Self;
            const Request::FUpdateCurrentCounterMasterFromGitHubRequestPtr Request;
        public:
            explicit FUpdateFromGitHubTask(
                const TSharedPtr<FCurrentCounterMasterDomain>& Self,
                const Request::FUpdateCurrentCounterMasterFromGitHubRequestPtr Request
            );

            FUpdateFromGitHubTask(
                const FUpdateFromGitHubTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Domain::Model::FCurrentCounterMasterDomain>> Result
            ) override;
        };
        friend FUpdateFromGitHubTask;

        TSharedPtr<FAsyncTask<FUpdateFromGitHubTask>> UpdateFromGitHub(
            Request::FUpdateCurrentCounterMasterFromGitHubRequestPtr Request
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            FString ChildType
        );

        static FString CreateCacheKey(
        );

        class GS2GLOBALCOUNTER_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::GlobalCounter::Model::FCurrentCounterMaster>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FCurrentCounterMasterDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FCurrentCounterMasterDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::GlobalCounter::Model::FCurrentCounterMaster>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::GlobalCounter::Model::FCurrentCounterMasterPtr)> Callback
        );

        class GS2GLOBALCOUNTER_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FCurrentCounterMasterDomain> Self;
            const TFunction<void(Gs2::GlobalCounter::Model::FCurrentCounterMasterPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FCurrentCounterMasterDomain>& Self,
                TFunction<void(Gs2::GlobalCounter::Model::FCurrentCounterMasterPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::GlobalCounter::Model::FCurrentCounterMasterPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FCurrentCounterMasterDomain> FCurrentCounterMasterDomainPtr;
}
