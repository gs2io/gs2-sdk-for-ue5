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
#include "Experience/Domain/Iterator/DescribeNamespacesIterator.h"
#include "Experience/Domain/Iterator/DescribeExperienceModelMastersIterator.h"
#include "Experience/Domain/Iterator/DescribeExperienceModelsIterator.h"
#include "Experience/Domain/Iterator/DescribeThresholdMastersIterator.h"
#include "Experience/Domain/Iterator/DescribeStatusesIterator.h"
#include "Experience/Domain/Iterator/DescribeStatusesByUserIdIterator.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::Experience::Domain
{
    class FGs2ExperienceDomain;
    typedef TSharedPtr<FGs2ExperienceDomain> FGs2ExperienceDomainPtr;
}

namespace Gs2::Experience::Domain::Model
{
    class FNamespaceDomain;
    class FExperienceModelMasterDomain;
    class FExperienceModelDomain;
    class FThresholdMasterDomain;
    class FCurrentExperienceMasterDomain;
    class FUserDomain;
    class FUserAccessTokenDomain;
    class FStatusDomain;
    class FStatusAccessTokenDomain;
    class FLevelSyncDomain;
    class FLevelSyncAccessTokenDomain;

    class GS2EXPERIENCE_API FLevelSyncDomain:
        public TSharedFromThis<FLevelSyncDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const Experience::Domain::FGs2ExperienceDomainPtr Service;
        const Gs2::Experience::FGs2ExperienceRestClientPtr Client;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::Experience::Model::FAcquireAction>>> RevertAcquireActions;
        TSharedPtr<TArray<TSharedPtr<Gs2::Experience::Model::FAcquireAction>>> GetRevertAcquireActions() const
        {
            return RevertAcquireActions;
        }
        TOptional<FString> NamespaceName;
        TOptional<FString> UserId;
        TOptional<FString> ExperienceName;
    private:

        FString ParentKey;

    public:

        FLevelSyncDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Experience::Domain::FGs2ExperienceDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> UserId,
            const TOptional<FString> ExperienceName
            // ReSharper disable once CppMemberInitializersOrder
        );

        FLevelSyncDomain(
            const FLevelSyncDomain& From
        );



        class GS2EXPERIENCE_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Model::FLevelSync>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FLevelSyncDomain> Self;
            const Request::FGetLevelSyncByUserIdRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FLevelSyncDomain>& Self,
                const Request::FGetLevelSyncByUserIdRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Model::FLevelSync>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetLevelSyncByUserIdRequestPtr Request
        );



        class GS2EXPERIENCE_API FSetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FLevelSyncDomain>,
            public TSharedFromThis<FSetTask>
        {
            const TSharedPtr<FLevelSyncDomain> Self;
            const Request::FSetLevelSyncByUserIdRequestPtr Request;
        public:
            explicit FSetTask(
                const TSharedPtr<FLevelSyncDomain>& Self,
                const Request::FSetLevelSyncByUserIdRequestPtr Request
            );

            FSetTask(
                const FSetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FLevelSyncDomain>> Result
            ) override;
        };
        friend FSetTask;

        TSharedPtr<FAsyncTask<FSetTask>> Set(
            Request::FSetLevelSyncByUserIdRequestPtr Request
        );



        class GS2EXPERIENCE_API FSetCapacityTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FLevelSyncDomain>,
            public TSharedFromThis<FSetCapacityTask>
        {
            const TSharedPtr<FLevelSyncDomain> Self;
            const Request::FSetLevelSyncCapacityByUserIdRequestPtr Request;
        public:
            explicit FSetCapacityTask(
                const TSharedPtr<FLevelSyncDomain>& Self,
                const Request::FSetLevelSyncCapacityByUserIdRequestPtr Request
            );

            FSetCapacityTask(
                const FSetCapacityTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FLevelSyncDomain>> Result
            ) override;
        };
        friend FSetCapacityTask;

        TSharedPtr<FAsyncTask<FSetCapacityTask>> SetCapacity(
            Request::FSetLevelSyncCapacityByUserIdRequestPtr Request
        );



        class GS2EXPERIENCE_API FAddCapacityTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FLevelSyncDomain>,
            public TSharedFromThis<FAddCapacityTask>
        {
            const TSharedPtr<FLevelSyncDomain> Self;
            const Request::FAddLevelSyncCapacityByUserIdRequestPtr Request;
        public:
            explicit FAddCapacityTask(
                const TSharedPtr<FLevelSyncDomain>& Self,
                const Request::FAddLevelSyncCapacityByUserIdRequestPtr Request
            );

            FAddCapacityTask(
                const FAddCapacityTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FLevelSyncDomain>> Result
            ) override;
        };
        friend FAddCapacityTask;

        TSharedPtr<FAsyncTask<FAddCapacityTask>> AddCapacity(
            Request::FAddLevelSyncCapacityByUserIdRequestPtr Request
        );



        class GS2EXPERIENCE_API FSubCapacityTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FLevelSyncDomain>,
            public TSharedFromThis<FSubCapacityTask>
        {
            const TSharedPtr<FLevelSyncDomain> Self;
            const Request::FSubLevelSyncCapacityByUserIdRequestPtr Request;
        public:
            explicit FSubCapacityTask(
                const TSharedPtr<FLevelSyncDomain>& Self,
                const Request::FSubLevelSyncCapacityByUserIdRequestPtr Request
            );

            FSubCapacityTask(
                const FSubCapacityTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FLevelSyncDomain>> Result
            ) override;
        };
        friend FSubCapacityTask;

        TSharedPtr<FAsyncTask<FSubCapacityTask>> SubCapacity(
            Request::FSubLevelSyncCapacityByUserIdRequestPtr Request
        );



        class GS2EXPERIENCE_API FDeleteTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FLevelSyncDomain>,
            public TSharedFromThis<FDeleteTask>
        {
            const TSharedPtr<FLevelSyncDomain> Self;
            const Request::FDeleteLevelSyncByUserIdRequestPtr Request;
        public:
            explicit FDeleteTask(
                const TSharedPtr<FLevelSyncDomain>& Self,
                const Request::FDeleteLevelSyncByUserIdRequestPtr Request
            );

            FDeleteTask(
                const FDeleteTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FLevelSyncDomain>> Result
            ) override;
        };
        friend FDeleteTask;

        TSharedPtr<FAsyncTask<FDeleteTask>> Delete(
            Request::FDeleteLevelSyncByUserIdRequestPtr Request
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> UserId,
            TOptional<FString> ExperienceName,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> ExperienceName
        );

        class GS2EXPERIENCE_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Model::FLevelSync>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FLevelSyncDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FLevelSyncDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Model::FLevelSync>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::Experience::Model::FLevelSyncPtr)> Callback
        );

        class GS2EXPERIENCE_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FLevelSyncDomain> Self;
            const TFunction<void(Gs2::Experience::Model::FLevelSyncPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FLevelSyncDomain>& Self,
                TFunction<void(Gs2::Experience::Model::FLevelSyncPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::Experience::Model::FLevelSyncPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FLevelSyncDomain> FLevelSyncDomainPtr;
}
