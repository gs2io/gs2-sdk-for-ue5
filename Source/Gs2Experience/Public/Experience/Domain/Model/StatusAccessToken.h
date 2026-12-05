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

    class GS2EXPERIENCE_API FStatusAccessTokenDomain:
        public TSharedFromThis<FStatusAccessTokenDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const Experience::Domain::FGs2ExperienceDomainPtr Service;
        const Gs2::Experience::FGs2ExperienceRestClientPtr Client;

        public:
        TOptional<FString> Body;
        TOptional<FString> Signature;
        TSharedPtr<TArray<TSharedPtr<Gs2::Experience::Model::FAcquireAction>>> RevertAcquireActions;
        TOptional<FString> GetBody() const
        {
            return Body;
        }
        TOptional<FString> GetSignature() const
        {
            return Signature;
        }
        TSharedPtr<TArray<TSharedPtr<Gs2::Experience::Model::FAcquireAction>>> GetRevertAcquireActions() const
        {
            return RevertAcquireActions;
        }
        TOptional<FString> NamespaceName;
        Gs2::Auth::Model::FAccessTokenPtr AccessToken;
        TOptional<FString> UserId() const { return AccessToken->GetUserId(); }
        TOptional<FString> ExperienceName;
        TOptional<FString> PropertyId;
    private:

        FString ParentKey;

    public:

        FStatusAccessTokenDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Experience::Domain::FGs2ExperienceDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const Gs2::Auth::Model::FAccessTokenPtr& AccessToken,
            const TOptional<FString> ExperienceName,
            const TOptional<FString> PropertyId
            // ReSharper disable once CppMemberInitializersOrder
        );

        FStatusAccessTokenDomain(
            const FStatusAccessTokenDomain& From
        );



        class GS2EXPERIENCE_API FGetTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Model::FStatus>,
            public TSharedFromThis<FGetTask>
        {
            const TSharedPtr<FStatusAccessTokenDomain> Self;
            const Request::FGetStatusRequestPtr Request;
        public:
            explicit FGetTask(
                const TSharedPtr<FStatusAccessTokenDomain>& Self,
                const Request::FGetStatusRequestPtr Request
            );

            FGetTask(
                const FGetTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Model::FStatus>> Result
            ) override;
        };
        friend FGetTask;

        TSharedPtr<FAsyncTask<FGetTask>> Get(
            Request::FGetStatusRequestPtr Request
        );



        class GS2EXPERIENCE_API FGetWithSignatureTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>,
            public TSharedFromThis<FGetWithSignatureTask>
        {
            const TSharedPtr<FStatusAccessTokenDomain> Self;
            const Request::FGetStatusWithSignatureRequestPtr Request;
        public:
            explicit FGetWithSignatureTask(
                const TSharedPtr<FStatusAccessTokenDomain>& Self,
                const Request::FGetStatusWithSignatureRequestPtr Request
            );

            FGetWithSignatureTask(
                const FGetWithSignatureTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>> Result
            ) override;
        };
        friend FGetWithSignatureTask;

        TSharedPtr<FAsyncTask<FGetWithSignatureTask>> GetWithSignature(
            Request::FGetStatusWithSignatureRequestPtr Request
        );



        class GS2EXPERIENCE_API FSubExperienceTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>,
            public TSharedFromThis<FSubExperienceTask>
        {
            const TSharedPtr<FStatusAccessTokenDomain> Self;
            const Request::FSubExperienceRequestPtr Request;
        public:
            explicit FSubExperienceTask(
                const TSharedPtr<FStatusAccessTokenDomain>& Self,
                const Request::FSubExperienceRequestPtr Request
            );

            FSubExperienceTask(
                const FSubExperienceTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>> Result
            ) override;
        };
        friend FSubExperienceTask;

        TSharedPtr<FAsyncTask<FSubExperienceTask>> SubExperience(
            Request::FSubExperienceRequestPtr Request
        );



        class GS2EXPERIENCE_API FSubRankCapTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>,
            public TSharedFromThis<FSubRankCapTask>
        {
            const TSharedPtr<FStatusAccessTokenDomain> Self;
            const Request::FSubRankCapRequestPtr Request;
        public:
            explicit FSubRankCapTask(
                const TSharedPtr<FStatusAccessTokenDomain>& Self,
                const Request::FSubRankCapRequestPtr Request
            );

            FSubRankCapTask(
                const FSubRankCapTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>> Result
            ) override;
        };
        friend FSubRankCapTask;

        TSharedPtr<FAsyncTask<FSubRankCapTask>> SubRankCap(
            Request::FSubRankCapRequestPtr Request
        );



        class GS2EXPERIENCE_API FVerifyRankTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>,
            public TSharedFromThis<FVerifyRankTask>
        {
            const TSharedPtr<FStatusAccessTokenDomain> Self;
            const Request::FVerifyRankRequestPtr Request;
        public:
            explicit FVerifyRankTask(
                const TSharedPtr<FStatusAccessTokenDomain>& Self,
                const Request::FVerifyRankRequestPtr Request
            );

            FVerifyRankTask(
                const FVerifyRankTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>> Result
            ) override;
        };
        friend FVerifyRankTask;

        TSharedPtr<FAsyncTask<FVerifyRankTask>> VerifyRank(
            Request::FVerifyRankRequestPtr Request
        );



        class GS2EXPERIENCE_API FVerifyRankCapTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>,
            public TSharedFromThis<FVerifyRankCapTask>
        {
            const TSharedPtr<FStatusAccessTokenDomain> Self;
            const Request::FVerifyRankCapRequestPtr Request;
        public:
            explicit FVerifyRankCapTask(
                const TSharedPtr<FStatusAccessTokenDomain>& Self,
                const Request::FVerifyRankCapRequestPtr Request
            );

            FVerifyRankCapTask(
                const FVerifyRankCapTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Domain::Model::FStatusAccessTokenDomain>> Result
            ) override;
        };
        friend FVerifyRankCapTask;

        TSharedPtr<FAsyncTask<FVerifyRankCapTask>> VerifyRankCap(
            Request::FVerifyRankCapRequestPtr Request
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> UserId,
            TOptional<FString> ExperienceName,
            TOptional<FString> PropertyId,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> ExperienceName,
            TOptional<FString> PropertyId
        );

        class GS2EXPERIENCE_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Experience::Model::FStatus>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FStatusAccessTokenDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FStatusAccessTokenDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Experience::Model::FStatus>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::Experience::Model::FStatusPtr)> Callback
        );

        class GS2EXPERIENCE_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FStatusAccessTokenDomain> Self;
            const TFunction<void(Gs2::Experience::Model::FStatusPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FStatusAccessTokenDomain>& Self,
                TFunction<void(Gs2::Experience::Model::FStatusPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::Experience::Model::FStatusPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FStatusAccessTokenDomain> FStatusAccessTokenDomainPtr;
}
