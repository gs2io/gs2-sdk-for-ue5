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

#pragma once

#include "CoreMinimal.h"
#include "GlobalCounter/Domain/Model/ContributionAccessToken.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzCounter.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzContribution.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzReceivedReward.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzCounterModel.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzCounterReward.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzAcquireAction.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzConfig.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzVerifyActionResult.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzConsumeActionResult.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzAcquireActionResult.h"
#include "GlobalCounter/Model/Gs2GlobalCounterEzTransactionResult.h"
#include "Gs2GlobalCounterEzContributionGameSessionDomain.h"
#include "GlobalCounter/Domain/Iterator/Gs2GlobalCounterEzDescribeContributionsIterator.h"
#include "Core/EzTransactionGameSessionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::GlobalCounter::Domain::Model
{

    class EZGS2_API FEzContributionGameSessionDomain final :
        public TSharedFromThis<FEzContributionGameSessionDomain>
    {
        Gs2::GlobalCounter::Domain::Model::FContributionAccessTokenDomainPtr Domain;
        Gs2::UE5::Util::IGameSessionPtr GameSession;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TOptional<FString> NamespaceName() const;
        TOptional<FString> UserId() const;
        TOptional<FString> CounterName() const;
        TOptional<FString> TargetId() const;
        TOptional<int64> Season() const;

        FEzContributionGameSessionDomain(
            Gs2::GlobalCounter::Domain::Model::FContributionAccessTokenDomainPtr Domain,
            Gs2::UE5::Util::IGameSessionPtr GameSession,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        class EZGS2_API FModelTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::GlobalCounter::Model::FEzContribution>,
            public TSharedFromThis<FModelTask>
        {
            TSharedPtr<FEzContributionGameSessionDomain> Self;

        public:
            explicit FModelTask(
                TSharedPtr<FEzContributionGameSessionDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzContributionPtr> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        Gs2::Core::Domain::CallbackID Subscribe(TFunction<void(Gs2::UE5::GlobalCounter::Model::FEzContributionPtr)> Callback);

        void Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId);

    };
    typedef TSharedPtr<FEzContributionGameSessionDomain> FEzContributionGameSessionDomainPtr;
}
