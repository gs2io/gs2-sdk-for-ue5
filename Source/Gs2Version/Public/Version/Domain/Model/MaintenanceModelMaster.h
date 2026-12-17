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
#include "Version/Domain/Iterator/DescribeNamespacesIterator.h"
#include "Version/Domain/Iterator/DescribeVersionModelMastersIterator.h"
#include "Version/Domain/Iterator/DescribeVersionModelsIterator.h"
#include "Version/Domain/Iterator/DescribeMaintenanceModelMastersIterator.h"
#include "Version/Domain/Iterator/DescribeMaintenanceModelsIterator.h"
#include "Version/Domain/Iterator/DescribeAcceptVersionsIterator.h"
#include "Version/Domain/Iterator/DescribeAcceptVersionsByUserIdIterator.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::Version::Domain
{
    class FGs2VersionDomain;
    typedef TSharedPtr<FGs2VersionDomain> FGs2VersionDomainPtr;
}

namespace Gs2::Version::Domain::Model
{
    class FNamespaceDomain;
    class FVersionModelMasterDomain;
    class FVersionModelDomain;
    class FMaintenanceModelMasterDomain;
    class FMaintenanceModelDomain;
    class FAcceptVersionDomain;
    class FAcceptVersionAccessTokenDomain;
    class FCheckerDomain;
    class FCheckerAccessTokenDomain;
    class FUserDomain;
    class FUserAccessTokenDomain;
    class FCurrentVersionMasterDomain;

    class GS2VERSION_API FMaintenanceModelMasterDomain:
        public TSharedFromThis<FMaintenanceModelMasterDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const Version::Domain::FGs2VersionDomainPtr Service;
        const Gs2::Version::FGs2VersionRestClientPtr Client;

        public:
        TOptional<FString> NamespaceName;
        TOptional<FString> MaintenanceName;
    private:

        FString ParentKey;

    public:

        FMaintenanceModelMasterDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Version::Domain::FGs2VersionDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> MaintenanceName
            // ReSharper disable once CppMemberInitializersOrder
        );

        FMaintenanceModelMasterDomain(
            const FMaintenanceModelMasterDomain& From
        );



        class GS2VERSION_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Model::FMaintenanceModelMaster>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FMaintenanceModelMasterDomain> Self;
            const Request::FGetMaintenanceModelMasterRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FMaintenanceModelMasterDomain>& Self,
                const Request::FGetMaintenanceModelMasterRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Model::FMaintenanceModelMaster>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetMaintenanceModelMasterRequestPtr Request
        );



        class GS2VERSION_API FUpdateTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Domain::Model::FMaintenanceModelMasterDomain>,
            public TSharedFromThis<FUpdateTask>
        {
            const TSharedPtr<FMaintenanceModelMasterDomain> Self;
            const Request::FUpdateMaintenanceModelMasterRequestPtr Request;
        public:
            explicit FUpdateTask(
                const TSharedPtr<FMaintenanceModelMasterDomain>& Self,
                const Request::FUpdateMaintenanceModelMasterRequestPtr Request
            );

            FUpdateTask(
                const FUpdateTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Domain::Model::FMaintenanceModelMasterDomain>> Result
            ) override;
        };
        friend FUpdateTask;

        TSharedPtr<FAsyncTask<FUpdateTask>> Update(
            Request::FUpdateMaintenanceModelMasterRequestPtr Request
        );



        class GS2VERSION_API FDeleteTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Domain::Model::FMaintenanceModelMasterDomain>,
            public TSharedFromThis<FDeleteTask>
        {
            const TSharedPtr<FMaintenanceModelMasterDomain> Self;
            const Request::FDeleteMaintenanceModelMasterRequestPtr Request;
        public:
            explicit FDeleteTask(
                const TSharedPtr<FMaintenanceModelMasterDomain>& Self,
                const Request::FDeleteMaintenanceModelMasterRequestPtr Request
            );

            FDeleteTask(
                const FDeleteTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Domain::Model::FMaintenanceModelMasterDomain>> Result
            ) override;
        };
        friend FDeleteTask;

        TSharedPtr<FAsyncTask<FDeleteTask>> Delete(
            Request::FDeleteMaintenanceModelMasterRequestPtr Request
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> MaintenanceName,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> MaintenanceName
        );

        class GS2VERSION_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Model::FMaintenanceModelMaster>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FMaintenanceModelMasterDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FMaintenanceModelMasterDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Model::FMaintenanceModelMaster>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::Version::Model::FMaintenanceModelMasterPtr)> Callback
        );

        class GS2VERSION_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FMaintenanceModelMasterDomain> Self;
            const TFunction<void(Gs2::Version::Model::FMaintenanceModelMasterPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FMaintenanceModelMasterDomain>& Self,
                TFunction<void(Gs2::Version::Model::FMaintenanceModelMasterPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::Version::Model::FMaintenanceModelMasterPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FMaintenanceModelMasterDomain> FMaintenanceModelMasterDomainPtr;
}
