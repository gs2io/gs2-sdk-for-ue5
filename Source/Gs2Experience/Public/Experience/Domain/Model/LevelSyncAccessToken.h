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
#include "Experience/Gs2Experience.h"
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

    class GS2EXPERIENCE_API FLevelSyncAccessTokenDomain:
        public TSharedFromThis<FLevelSyncAccessTokenDomain>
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
        Gs2::Auth::Model::FAccessTokenPtr AccessToken;
        TOptional<FString> UserId() const { return AccessToken->GetUserId(); }
        TOptional<FString> ExperienceName;
    private:

        FString ParentKey;

    public:

        FLevelSyncAccessTokenDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Experience::Domain::FGs2ExperienceDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
            const TOptional<FString> ExperienceName
            // ReSharper disable once CppMemberInitializersOrder
        );

        FLevelSyncAccessTokenDomain(
            const FLevelSyncAccessTokenDomain& From
        );



        class GS2EXPERIENCE_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Model::FLevelSync>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FLevelSyncAccessTokenDomain> Self;
            const Request::FGetLevelSyncRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FLevelSyncAccessTokenDomain>& Self,
                const Request::FGetLevelSyncRequestPtr Request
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
            Request::FGetLevelSyncRequestPtr Request
        );



        class GS2EXPERIENCE_API FSetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FLevelSyncAccessTokenDomain>,
            public TSharedFromThis<FSetTask>
        {
            const TSharedPtr<FLevelSyncAccessTokenDomain> Self;
            const Request::FSetLevelSyncRequestPtr Request;
        public:
            explicit FSetTask(
                const TSharedPtr<FLevelSyncAccessTokenDomain>& Self,
                const Request::FSetLevelSyncRequestPtr Request
            );

            FSetTask(
                const FSetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FLevelSyncAccessTokenDomain>> Result
            ) override;
        };
        friend FSetTask;

        TSharedPtr<FAsyncTask<FSetTask>> Set(
            Request::FSetLevelSyncRequestPtr Request
        );



        class GS2EXPERIENCE_API FSubCapacityTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FLevelSyncAccessTokenDomain>,
            public TSharedFromThis<FSubCapacityTask>
        {
            const TSharedPtr<FLevelSyncAccessTokenDomain> Self;
            const Request::FSubLevelSyncCapacityRequestPtr Request;
        public:
            explicit FSubCapacityTask(
                const TSharedPtr<FLevelSyncAccessTokenDomain>& Self,
                const Request::FSubLevelSyncCapacityRequestPtr Request
            );

            FSubCapacityTask(
                const FSubCapacityTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FLevelSyncAccessTokenDomain>> Result
            ) override;
        };
        friend FSubCapacityTask;

        TSharedPtr<FAsyncTask<FSubCapacityTask>> SubCapacity(
            Request::FSubLevelSyncCapacityRequestPtr Request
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
            const TSharedPtr<FLevelSyncAccessTokenDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FLevelSyncAccessTokenDomain> Self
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
            const TSharedPtr<FLevelSyncAccessTokenDomain> Self;
            const TFunction<void(Gs2::Experience::Model::FLevelSyncPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FLevelSyncAccessTokenDomain>& Self,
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

    typedef TSharedPtr<FLevelSyncAccessTokenDomain> FLevelSyncAccessTokenDomainPtr;
}
