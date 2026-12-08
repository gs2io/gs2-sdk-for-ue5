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
#include "Chat/Domain/Iterator/DescribeNamespacesIterator.h"
#include "Chat/Domain/Iterator/DescribeRoomsIterator.h"
#include "Chat/Domain/Iterator/DescribeMessagesIterator.h"
#include "Chat/Domain/Iterator/DescribeMessagesByUserIdIterator.h"
#include "Chat/Domain/Iterator/DescribeLatestMessagesIterator.h"
#include "Chat/Domain/Iterator/DescribeLatestMessagesByUserIdIterator.h"
#include "Chat/Domain/Iterator/DescribeSubscribesIterator.h"
#include "Chat/Domain/Iterator/DescribeSubscribesByUserIdIterator.h"
#include "Chat/Domain/Iterator/DescribeSubscribesByRoomNameIterator.h"
#include "Chat/Domain/Iterator/DescribePostBansIterator.h"
#include "Chat/Domain/Iterator/DescribePostBansByUserIdIterator.h"
#include "Chat/Domain/Iterator/DescribeCategoryModelsIterator.h"
#include "Chat/Domain/Iterator/DescribeCategoryModelMastersIterator.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::Chat::Domain
{
    class FGs2ChatDomain;
    typedef TSharedPtr<FGs2ChatDomain> FGs2ChatDomainPtr;
}

namespace Gs2::Chat::Domain::Model
{
    class FNamespaceDomain;
    class FRoomDomain;
    class FRoomAccessTokenDomain;
    class FMessageDomain;
    class FMessageAccessTokenDomain;
    class FSubscribeDomain;
    class FSubscribeAccessTokenDomain;
    class FPostBanDomain;
    class FPostBanAccessTokenDomain;
    class FCategoryModelDomain;
    class FCategoryModelMasterDomain;
    class FCurrentModelMasterDomain;
    class FUserDomain;
    class FUserAccessTokenDomain;

    class GS2CHAT_API FCategoryModelMasterDomain:
        public TSharedFromThis<FCategoryModelMasterDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const Chat::Domain::FGs2ChatDomainPtr Service;
        const Gs2::Chat::FGs2ChatRestClientPtr Client;

        public:
        TOptional<FString> NamespaceName;
        TOptional<int32> Category;
    private:

        FString ParentKey;

    public:

        FCategoryModelMasterDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Chat::Domain::FGs2ChatDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<int32> Category
            // ReSharper disable once CppMemberInitializersOrder
        );

        FCategoryModelMasterDomain(
            const FCategoryModelMasterDomain& From
        );



        class GS2CHAT_API FCreateTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Chat::Domain::Model::FCategoryModelMasterDomain>,
            public TSharedFromThis<FCreateTask>
        {
            const TSharedPtr<FCategoryModelMasterDomain> Self;
            const Request::FCreateCategoryModelMasterRequestPtr Request;
        public:
            explicit FCreateTask(
                const TSharedPtr<FCategoryModelMasterDomain>& Self,
                const Request::FCreateCategoryModelMasterRequestPtr Request
            );

            FCreateTask(
                const FCreateTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Chat::Domain::Model::FCategoryModelMasterDomain>> Result
            ) override;
        };
        friend FCreateTask;

        TSharedPtr<FAsyncTask<FCreateTask>> Create(
            Request::FCreateCategoryModelMasterRequestPtr Request
        );



        class GS2CHAT_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Chat::Model::FCategoryModelMaster>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FCategoryModelMasterDomain> Self;
            const Request::FGetCategoryModelMasterRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FCategoryModelMasterDomain>& Self,
                const Request::FGetCategoryModelMasterRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Chat::Model::FCategoryModelMaster>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetCategoryModelMasterRequestPtr Request
        );



        class GS2CHAT_API FUpdateTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Chat::Domain::Model::FCategoryModelMasterDomain>,
            public TSharedFromThis<FUpdateTask>
        {
            const TSharedPtr<FCategoryModelMasterDomain> Self;
            const Request::FUpdateCategoryModelMasterRequestPtr Request;
        public:
            explicit FUpdateTask(
                const TSharedPtr<FCategoryModelMasterDomain>& Self,
                const Request::FUpdateCategoryModelMasterRequestPtr Request
            );

            FUpdateTask(
                const FUpdateTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Chat::Domain::Model::FCategoryModelMasterDomain>> Result
            ) override;
        };
        friend FUpdateTask;

        TSharedPtr<FAsyncTask<FUpdateTask>> Update(
            Request::FUpdateCategoryModelMasterRequestPtr Request
        );



        class GS2CHAT_API FDeleteTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Chat::Domain::Model::FCategoryModelMasterDomain>,
            public TSharedFromThis<FDeleteTask>
        {
            const TSharedPtr<FCategoryModelMasterDomain> Self;
            const Request::FDeleteCategoryModelMasterRequestPtr Request;
        public:
            explicit FDeleteTask(
                const TSharedPtr<FCategoryModelMasterDomain>& Self,
                const Request::FDeleteCategoryModelMasterRequestPtr Request
            );

            FDeleteTask(
                const FDeleteTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Chat::Domain::Model::FCategoryModelMasterDomain>> Result
            ) override;
        };
        friend FDeleteTask;

        TSharedPtr<FAsyncTask<FDeleteTask>> Delete(
            Request::FDeleteCategoryModelMasterRequestPtr Request
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<int32> Category,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<int32> Category
        );

        class GS2CHAT_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Chat::Model::FCategoryModelMaster>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FCategoryModelMasterDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FCategoryModelMasterDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Chat::Model::FCategoryModelMaster>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::Chat::Model::FCategoryModelMasterPtr)> Callback
        );

        class GS2CHAT_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FCategoryModelMasterDomain> Self;
            const TFunction<void(Gs2::Chat::Model::FCategoryModelMasterPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FCategoryModelMasterDomain>& Self,
                TFunction<void(Gs2::Chat::Model::FCategoryModelMasterPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::Chat::Model::FCategoryModelMasterPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FCategoryModelMasterDomain> FCategoryModelMasterDomainPtr;
}
