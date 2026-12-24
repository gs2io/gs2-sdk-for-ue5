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

// ReSharper disable CppUnusedIncludeDirective

#pragma once

#include "Core/Domain/Gs2Core.h"
#include "Auth/Gs2Auth.h"
#include "Account/Gs2Account.h"
#include "Account/Domain/Iterator/DescribeNamespacesIterator.h"
#include "Account/Domain/Iterator/DescribeAccountsIterator.h"
#include "Account/Domain/Iterator/DescribeTakeOversIterator.h"
#include "Account/Domain/Iterator/DescribeTakeOversByUserIdIterator.h"
#include "Account/Domain/Iterator/DescribePlatformIdsIterator.h"
#include "Account/Domain/Iterator/DescribePlatformIdsByUserIdIterator.h"
#include "Account/Domain/Iterator/DescribeRevocationResultsIterator.h"
#include "Account/Domain/Iterator/DescribeRevocationResultsByUserIdIterator.h"
#include "Account/Domain/Iterator/DescribeTakeOverTypeModelsIterator.h"
#include "Account/Domain/Iterator/DescribeTakeOverTypeModelMastersIterator.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::Account::Domain
{
    class FGs2AccountDomain;
    typedef TSharedPtr<FGs2AccountDomain> FGs2AccountDomainPtr;
}

namespace Gs2::Account::Domain::Model
{
    class FNamespaceDomain;
    class FAccountDomain;
    class FAccountAccessTokenDomain;
    class FTakeOverDomain;
    class FTakeOverAccessTokenDomain;
    class FPlatformIdDomain;
    class FPlatformIdAccessTokenDomain;
    class FDataOwnerDomain;
    class FDataOwnerAccessTokenDomain;
    class FRevocationResultDomain;
    class FTakeOverTypeModelDomain;
    class FTakeOverTypeModelMasterDomain;
    class FCurrentModelMasterDomain;

    class GS2ACCOUNT_API FAccountAccessTokenDomain:
        public TSharedFromThis<FAccountAccessTokenDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const Account::Domain::FGs2AccountDomainPtr Service;
        const Gs2::Account::FGs2AccountRestClientPtr Client;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::Account::Model::FBanStatus>>> BanStatuses;
        TOptional<FString> Body;
        TOptional<FString> Signature;
        TOptional<FString> NextPageToken;
        TSharedPtr<TArray<TSharedPtr<Gs2::Account::Model::FBanStatus>>> GetBanStatuses() const
        {
            return BanStatuses;
        }
        TOptional<FString> GetBody() const
        {
            return Body;
        }
        TOptional<FString> GetSignature() const
        {
            return Signature;
        }
        TOptional<FString> GetNextPageToken() const
        {
            return NextPageToken;
        }
        TOptional<FString> NamespaceName;
        Gs2::Auth::Model::FAccessTokenPtr AccessToken;
        TOptional<FString> UserId() const { return AccessToken->GetUserId(); }
    private:

        FString ParentKey;

    public:

        FAccountAccessTokenDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Account::Domain::FGs2AccountDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const Gs2::Auth::Model::FAccessTokenPtr& AccessToken
            // ReSharper disable once CppMemberInitializersOrder
        );

        FAccountAccessTokenDomain(
            const FAccountAccessTokenDomain& From
        );



        class GS2ACCOUNT_API FRequestDeletionTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Account::Domain::Model::FAccountAccessTokenDomain>,
            public TSharedFromThis<FRequestDeletionTask>
        {
            const TSharedPtr<FAccountAccessTokenDomain> Self;
            const Request::FRequestDeletionRequestPtr Request;
        public:
            explicit FRequestDeletionTask(
                const TSharedPtr<FAccountAccessTokenDomain>& Self,
                const Request::FRequestDeletionRequestPtr Request
            );

            FRequestDeletionTask(
                const FRequestDeletionTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountAccessTokenDomain>> Result
            ) override;
        };
        friend FRequestDeletionTask;

        TSharedPtr<FAsyncTask<FRequestDeletionTask>> RequestDeletion(
            Request::FRequestDeletionRequestPtr Request
        );



        class GS2ACCOUNT_API FExecuteDeletionTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Account::Domain::Model::FAccountAccessTokenDomain>,
            public TSharedFromThis<FExecuteDeletionTask>
        {
            const TSharedPtr<FAccountAccessTokenDomain> Self;
            const Request::FExecuteDeletionRequestPtr Request;
        public:
            explicit FExecuteDeletionTask(
                const TSharedPtr<FAccountAccessTokenDomain>& Self,
                const Request::FExecuteDeletionRequestPtr Request
            );

            FExecuteDeletionTask(
                const FExecuteDeletionTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FAccountAccessTokenDomain>> Result
            ) override;
        };
        friend FExecuteDeletionTask;

        TSharedPtr<FAsyncTask<FExecuteDeletionTask>> ExecuteDeletion(
            Request::FExecuteDeletionRequestPtr Request
        );



        class GS2ACCOUNT_API FIssueTakeOverCodeTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Account::Domain::Model::FTakeOverAccessTokenDomain>,
            public TSharedFromThis<FIssueTakeOverCodeTask>
        {
            const TSharedPtr<FAccountAccessTokenDomain> Self;
            const Request::FIssueTakeOverCodeRequestPtr Request;
        public:
            explicit FIssueTakeOverCodeTask(
                const TSharedPtr<FAccountAccessTokenDomain>& Self,
                const Request::FIssueTakeOverCodeRequestPtr Request
            );

            FIssueTakeOverCodeTask(
                const FIssueTakeOverCodeTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FTakeOverAccessTokenDomain>> Result
            ) override;
        };
        friend FIssueTakeOverCodeTask;

        TSharedPtr<FAsyncTask<FIssueTakeOverCodeTask>> IssueTakeOverCode(
            Request::FIssueTakeOverCodeRequestPtr Request
        );



        class GS2ACCOUNT_API FUpdateTakeOverOpenIdConnectTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Account::Domain::Model::FTakeOverAccessTokenDomain>,
            public TSharedFromThis<FUpdateTakeOverOpenIdConnectTask>
        {
            const TSharedPtr<FAccountAccessTokenDomain> Self;
            const Request::FUpdateTakeOverOpenIdConnectRequestPtr Request;
        public:
            explicit FUpdateTakeOverOpenIdConnectTask(
                const TSharedPtr<FAccountAccessTokenDomain>& Self,
                const Request::FUpdateTakeOverOpenIdConnectRequestPtr Request
            );

            FUpdateTakeOverOpenIdConnectTask(
                const FUpdateTakeOverOpenIdConnectTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FTakeOverAccessTokenDomain>> Result
            ) override;
        };
        friend FUpdateTakeOverOpenIdConnectTask;

        TSharedPtr<FAsyncTask<FUpdateTakeOverOpenIdConnectTask>> UpdateTakeOverOpenIdConnect(
            Request::FUpdateTakeOverOpenIdConnectRequestPtr Request
        );



        class GS2ACCOUNT_API FDeleteTakeOverTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Account::Domain::Model::FTakeOverAccessTokenDomain>,
            public TSharedFromThis<FDeleteTakeOverTask>
        {
            const TSharedPtr<FAccountAccessTokenDomain> Self;
            const Request::FDeleteTakeOverRequestPtr Request;
        public:
            explicit FDeleteTakeOverTask(
                const TSharedPtr<FAccountAccessTokenDomain>& Self,
                const Request::FDeleteTakeOverRequestPtr Request
            );

            FDeleteTakeOverTask(
                const FDeleteTakeOverTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Account::Domain::Model::FTakeOverAccessTokenDomain>> Result
            ) override;
        };
        friend FDeleteTakeOverTask;

        TSharedPtr<FAsyncTask<FDeleteTakeOverTask>> DeleteTakeOver(
            Request::FDeleteTakeOverRequestPtr Request
        );

        Gs2::Account::Domain::Iterator::FDescribeTakeOversIteratorPtr TakeOvers(
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeTakeOvers(
            TFunction<void()> Callback
        );

        class FCollectTakeOversTask;

        Gs2::Core::Domain::CallbackID SubscribeTakeOvers(
            TFunction<void(TArray<Gs2::Account::Model::FTakeOverPtr>)> Callback
        );

        void InvalidateTakeOvers();

        class GS2ACCOUNT_API FSubscribeTakeOversWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeTakeOversWithInitialCallTask>
        {
            const TSharedPtr<FAccountAccessTokenDomain> Self;
            const TFunction<void(TArray<Gs2::Account::Model::FTakeOverPtr>)> Callback;

        public:
            FSubscribeTakeOversWithInitialCallTask(const TSharedPtr<FAccountAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::Account::Model::FTakeOverPtr>)> Callback);
            FSubscribeTakeOversWithInitialCallTask(const FSubscribeTakeOversWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeTakeOversWithInitialCallTask>> SubscribeTakeOversWithInitialCall(
            TFunction<void(TArray<Gs2::Account::Model::FTakeOverPtr>)> Callback
        );
        void UnsubscribeTakeOvers(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::Account::Domain::Model::FTakeOverAccessTokenDomain> TakeOver(
            const int32 Type
        );

        TSharedPtr<Gs2::Account::Domain::Model::FDataOwnerAccessTokenDomain> DataOwner(
        );

        Gs2::Account::Domain::Iterator::FDescribePlatformIdsIteratorPtr PlatformIds(
        ) const;

        Gs2::Core::Domain::CallbackID SubscribePlatformIds(
            TFunction<void()> Callback
        );

        class FCollectPlatformIdsTask;

        Gs2::Core::Domain::CallbackID SubscribePlatformIds(
            TFunction<void(TArray<Gs2::Account::Model::FPlatformIdPtr>)> Callback
        );

        void InvalidatePlatformIds();

        class GS2ACCOUNT_API FSubscribePlatformIdsWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribePlatformIdsWithInitialCallTask>
        {
            const TSharedPtr<FAccountAccessTokenDomain> Self;
            const TFunction<void(TArray<Gs2::Account::Model::FPlatformIdPtr>)> Callback;

        public:
            FSubscribePlatformIdsWithInitialCallTask(const TSharedPtr<FAccountAccessTokenDomain>& Self, TFunction<void(TArray<Gs2::Account::Model::FPlatformIdPtr>)> Callback);
            FSubscribePlatformIdsWithInitialCallTask(const FSubscribePlatformIdsWithInitialCallTask& From);
            virtual Gs2::Core::Model::FGs2ErrorPtr Action(TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result) override;
        };

        TSharedPtr<FAsyncTask<FSubscribePlatformIdsWithInitialCallTask>> SubscribePlatformIdsWithInitialCall(
            TFunction<void(TArray<Gs2::Account::Model::FPlatformIdPtr>)> Callback
        );
        void UnsubscribePlatformIds(
            Gs2::Core::Domain::CallbackID CallbackID
        );

        TSharedPtr<Gs2::Account::Domain::Model::FPlatformIdAccessTokenDomain> PlatformId(
            const int32 Type
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> UserId,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> UserId
        );

        class GS2ACCOUNT_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Account::Model::FAccount>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FAccountAccessTokenDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FAccountAccessTokenDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Account::Model::FAccount>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::Account::Model::FAccountPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FAccountAccessTokenDomain> FAccountAccessTokenDomainPtr;
}
