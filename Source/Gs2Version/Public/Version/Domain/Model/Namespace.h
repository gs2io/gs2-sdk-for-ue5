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

    class GS2VERSION_API FNamespaceDomain:
        public TSharedFromThis<FNamespaceDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const Version::Domain::FGs2VersionDomainPtr Service;
        const Gs2::Version::FGs2VersionRestClientPtr Client;

        public:
        TOptional<FString> Status;
        TOptional<FString> Url;
        TOptional<FString> UploadToken;
        TOptional<FString> UploadUrl;
        TOptional<FString> NextPageToken;
        TOptional<FString> GetStatus() const
        {
            return Status;
        }
        TOptional<FString> GetUrl() const
        {
            return Url;
        }
        TOptional<FString> GetUploadToken() const
        {
            return UploadToken;
        }
        TOptional<FString> GetUploadUrl() const
        {
            return UploadUrl;
        }
        TOptional<FString> GetNextPageToken() const
        {
            return NextPageToken;
        }
        TOptional<FString> NamespaceName;
    private:

        FString ParentKey;

    public:

        FNamespaceDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Version::Domain::FGs2VersionDomainPtr& Service,
            const TOptional<FString> NamespaceName
            // ReSharper disable once CppMemberInitializersOrder
        );

        FNamespaceDomain(
            const FNamespaceDomain& From
        );



        class GS2VERSION_API FGetStatusTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Domain::Model::FNamespaceDomain>,
            public TSharedFromThis<FGetStatusTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const Request::FGetNamespaceStatusRequestPtr Request;
        public:
            explicit FGetStatusTask(
                const TSharedPtr<FNamespaceDomain>& Self,
                const Request::FGetNamespaceStatusRequestPtr Request
            );

            FGetStatusTask(
                const FGetStatusTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Domain::Model::FNamespaceDomain>> Result
            ) override;
        };
        friend FGetStatusTask;

        TSharedPtr<FAsyncTask<FGetStatusTask>> GetStatus(
            Request::FGetNamespaceStatusRequestPtr Request
        );



        class GS2VERSION_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Model::FNamespace>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const Request::FGetNamespaceRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FNamespaceDomain>& Self,
                const Request::FGetNamespaceRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Model::FNamespace>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetNamespaceRequestPtr Request
        );



        class GS2VERSION_API FUpdateTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Domain::Model::FNamespaceDomain>,
            public TSharedFromThis<FUpdateTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const Request::FUpdateNamespaceRequestPtr Request;
        public:
            explicit FUpdateTask(
                const TSharedPtr<FNamespaceDomain>& Self,
                const Request::FUpdateNamespaceRequestPtr Request
            );

            FUpdateTask(
                const FUpdateTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Domain::Model::FNamespaceDomain>> Result
            ) override;
        };
        friend FUpdateTask;

        TSharedPtr<FAsyncTask<FUpdateTask>> Update(
            Request::FUpdateNamespaceRequestPtr Request
        );



        class GS2VERSION_API FDeleteTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Domain::Model::FNamespaceDomain>,
            public TSharedFromThis<FDeleteTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const Request::FDeleteNamespaceRequestPtr Request;
        public:
            explicit FDeleteTask(
                const TSharedPtr<FNamespaceDomain>& Self,
                const Request::FDeleteNamespaceRequestPtr Request
            );

            FDeleteTask(
                const FDeleteTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Domain::Model::FNamespaceDomain>> Result
            ) override;
        };
        friend FDeleteTask;

        TSharedPtr<FAsyncTask<FDeleteTask>> Delete(
            Request::FDeleteNamespaceRequestPtr Request
        );



        class GS2VERSION_API FCreateMaintenanceModelMasterTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Domain::Model::FMaintenanceModelMasterDomain>,
            public TSharedFromThis<FCreateMaintenanceModelMasterTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const Request::FCreateMaintenanceModelMasterRequestPtr Request;
        public:
            explicit FCreateMaintenanceModelMasterTask(
                const TSharedPtr<FNamespaceDomain>& Self,
                const Request::FCreateMaintenanceModelMasterRequestPtr Request
            );

            FCreateMaintenanceModelMasterTask(
                const FCreateMaintenanceModelMasterTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Domain::Model::FMaintenanceModelMasterDomain>> Result
            ) override;
        };
        friend FCreateMaintenanceModelMasterTask;

        TSharedPtr<FAsyncTask<FCreateMaintenanceModelMasterTask>> CreateMaintenanceModelMaster(
            Request::FCreateMaintenanceModelMasterRequestPtr Request
        );



        class GS2VERSION_API FCreateVersionModelMasterTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Domain::Model::FVersionModelMasterDomain>,
            public TSharedFromThis<FCreateVersionModelMasterTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const Request::FCreateVersionModelMasterRequestPtr Request;
        public:
            explicit FCreateVersionModelMasterTask(
                const TSharedPtr<FNamespaceDomain>& Self,
                const Request::FCreateVersionModelMasterRequestPtr Request
            );

            FCreateVersionModelMasterTask(
                const FCreateVersionModelMasterTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Domain::Model::FVersionModelMasterDomain>> Result
            ) override;
        };
        friend FCreateVersionModelMasterTask;

        TSharedPtr<FAsyncTask<FCreateVersionModelMasterTask>> CreateVersionModelMaster(
            Request::FCreateVersionModelMasterRequestPtr Request
        );

        TSharedPtr<Gs2::Version::Domain::Model::FCurrentVersionMasterDomain> CurrentVersionMaster(
        );

        Gs2::Version::Domain::Iterator::FDescribeVersionModelsIteratorPtr VersionModels(
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeVersionModels(
            TFunction<void()> Callback
        );

        class FCollectVersionModelsTask;

        Gs2::Core::Domain::CallbackID SubscribeVersionModels(
            TFunction<void(TArray<Gs2::Version::Model::FVersionModelPtr>)> Callback
        );

        void InvalidateVersionModels();

        class GS2VERSION_API FSubscribeVersionModelsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeVersionModelsWithInitialCallTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const TFunction<void(TArray<Gs2::Version::Model::FVersionModelPtr>)> Callback;

        public:
            FSubscribeVersionModelsWithInitialCallTask(const TSharedPtr<FNamespaceDomain>& Self, TFunction<void(TArray<Gs2::Version::Model::FVersionModelPtr>)> Callback);
            FSubscribeVersionModelsWithInitialCallTask(const FSubscribeVersionModelsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeVersionModelsWithInitialCallTask>> SubscribeVersionModelsWithInitialCall(
            TFunction<void(TArray<Gs2::Version::Model::FVersionModelPtr>)> Callback
        );
        void UnsubscribeVersionModels(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::Version::Domain::Model::FVersionModelDomain> VersionModel(
            const FString VersionName
        );

        TSharedPtr<Gs2::Version::Domain::Model::FUserDomain> User(
            const FString UserId
        );

        TSharedPtr<Gs2::Version::Domain::Model::FUserAccessTokenDomain> AccessToken(
            Gs2::Auth::Model::FAccessTokenPtr AccessToken
        );

        Gs2::Version::Domain::Iterator::FDescribeMaintenanceModelsIteratorPtr MaintenanceModels(
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeMaintenanceModels(
            TFunction<void()> Callback
        );

        class FCollectMaintenanceModelsTask;

        Gs2::Core::Domain::CallbackID SubscribeMaintenanceModels(
            TFunction<void(TArray<Gs2::Version::Model::FMaintenanceModelPtr>)> Callback
        );

        void InvalidateMaintenanceModels();

        class GS2VERSION_API FSubscribeMaintenanceModelsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeMaintenanceModelsWithInitialCallTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const TFunction<void(TArray<Gs2::Version::Model::FMaintenanceModelPtr>)> Callback;

        public:
            FSubscribeMaintenanceModelsWithInitialCallTask(const TSharedPtr<FNamespaceDomain>& Self, TFunction<void(TArray<Gs2::Version::Model::FMaintenanceModelPtr>)> Callback);
            FSubscribeMaintenanceModelsWithInitialCallTask(const FSubscribeMaintenanceModelsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeMaintenanceModelsWithInitialCallTask>> SubscribeMaintenanceModelsWithInitialCall(
            TFunction<void(TArray<Gs2::Version::Model::FMaintenanceModelPtr>)> Callback
        );
        void UnsubscribeMaintenanceModels(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::Version::Domain::Model::FMaintenanceModelDomain> MaintenanceModel(
            const FString MaintenanceName
        );

        Gs2::Version::Domain::Iterator::FDescribeMaintenanceModelMastersIteratorPtr MaintenanceModelMasters(
            const TOptional<FString> NamePrefix = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeMaintenanceModelMasters(
            TFunction<void()> Callback
        );

        class FCollectMaintenanceModelMastersTask;

        Gs2::Core::Domain::CallbackID SubscribeMaintenanceModelMasters(
            TFunction<void(TArray<Gs2::Version::Model::FMaintenanceModelMasterPtr>)> Callback,const TOptional<FString> NamePrefix = TOptional<FString>()
        );

        void InvalidateMaintenanceModelMasters(const TOptional<FString> NamePrefix = TOptional<FString>());

        class GS2VERSION_API FSubscribeMaintenanceModelMastersWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeMaintenanceModelMastersWithInitialCallTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const TFunction<void(TArray<Gs2::Version::Model::FMaintenanceModelMasterPtr>)> Callback;
        const TOptional<FString> QueryNamePrefix;
        public:
            FSubscribeMaintenanceModelMastersWithInitialCallTask(const TSharedPtr<FNamespaceDomain>& Self, TFunction<void(TArray<Gs2::Version::Model::FMaintenanceModelMasterPtr>)> Callback,const TOptional<FString> NamePrefix);
            FSubscribeMaintenanceModelMastersWithInitialCallTask(const FSubscribeMaintenanceModelMastersWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeMaintenanceModelMastersWithInitialCallTask>> SubscribeMaintenanceModelMastersWithInitialCall(
            TFunction<void(TArray<Gs2::Version::Model::FMaintenanceModelMasterPtr>)> Callback,const TOptional<FString> NamePrefix = TOptional<FString>()
        );
        void UnsubscribeMaintenanceModelMasters(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::Version::Domain::Model::FMaintenanceModelMasterDomain> MaintenanceModelMaster(
            const FString MaintenanceName
        );

        Gs2::Version::Domain::Iterator::FDescribeVersionModelMastersIteratorPtr VersionModelMasters(
            const TOptional<FString> NamePrefix = TOptional<FString>()
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeVersionModelMasters(
            TFunction<void()> Callback
        );

        class FCollectVersionModelMastersTask;

        Gs2::Core::Domain::CallbackID SubscribeVersionModelMasters(
            TFunction<void(TArray<Gs2::Version::Model::FVersionModelMasterPtr>)> Callback,const TOptional<FString> NamePrefix = TOptional<FString>()
        );

        void InvalidateVersionModelMasters(const TOptional<FString> NamePrefix = TOptional<FString>());

        class GS2VERSION_API FSubscribeVersionModelMastersWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeVersionModelMastersWithInitialCallTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const TFunction<void(TArray<Gs2::Version::Model::FVersionModelMasterPtr>)> Callback;
        const TOptional<FString> QueryNamePrefix;
        public:
            FSubscribeVersionModelMastersWithInitialCallTask(const TSharedPtr<FNamespaceDomain>& Self, TFunction<void(TArray<Gs2::Version::Model::FVersionModelMasterPtr>)> Callback,const TOptional<FString> NamePrefix);
            FSubscribeVersionModelMastersWithInitialCallTask(const FSubscribeVersionModelMastersWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeVersionModelMastersWithInitialCallTask>> SubscribeVersionModelMastersWithInitialCall(
            TFunction<void(TArray<Gs2::Version::Model::FVersionModelMasterPtr>)> Callback,const TOptional<FString> NamePrefix = TOptional<FString>()
        );
        void UnsubscribeVersionModelMasters(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::Version::Domain::Model::FVersionModelMasterDomain> VersionModelMaster(
            const FString VersionName
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> NamespaceName
        );

        class GS2VERSION_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Version::Model::FNamespace>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FNamespaceDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Version::Model::FNamespace>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::Version::Model::FNamespacePtr)> Callback
        );

        class GS2VERSION_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FNamespaceDomain> Self;
            const TFunction<void(Gs2::Version::Model::FNamespacePtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FNamespaceDomain>& Self,
                TFunction<void(Gs2::Version::Model::FNamespacePtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::Version::Model::FNamespacePtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FNamespaceDomain> FNamespaceDomainPtr;
}
