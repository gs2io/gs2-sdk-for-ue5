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
#include "Schedule/Domain/Model/TriggerAccessToken.h"
#include "Schedule/Model/Gs2ScheduleEzTrigger.h"
#include "Schedule/Model/Gs2ScheduleEzEvent.h"
#include "Schedule/Model/Gs2ScheduleEzRepeatSchedule.h"
#include "Schedule/Model/Gs2ScheduleEzAcquireAction.h"
#include "Gs2ScheduleEzTriggerGameSessionDomain.h"
#include "Schedule/Domain/Iterator/Gs2ScheduleEzDescribeTriggersIterator.h"
#include "Core/EzTransactionGameSessionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::Schedule::Domain::Model
{

    class EZGS2_API FEzTriggerGameSessionDomain final :
        public TSharedFromThis<FEzTriggerGameSessionDomain>
    {
        Gs2::Schedule::Domain::Model::FTriggerAccessTokenDomainPtr Domain;
        Gs2::UE5::Util::IGameSessionPtr GameSession;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Schedule::Model::FEzAcquireAction>>> RevertAcquireActions() const;
        TOptional<FString> NamespaceName() const;
        TOptional<FString> UserId() const;
        TOptional<FString> TriggerName() const;

        FEzTriggerGameSessionDomain(
            Gs2::Schedule::Domain::Model::FTriggerAccessTokenDomainPtr Domain,
            Gs2::UE5::Util::IGameSessionPtr GameSession,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        class EZGS2_API FModelTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Schedule::Model::FEzTrigger>,
            public TSharedFromThis<FModelTask>
        {
            TSharedPtr<FEzTriggerGameSessionDomain> Self;

        public:
            explicit FModelTask(
                TSharedPtr<FEzTriggerGameSessionDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<Gs2::UE5::Schedule::Model::FEzTriggerPtr> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        Gs2::Core::Domain::CallbackID Subscribe(TFunction<void(Gs2::UE5::Schedule::Model::FEzTriggerPtr)> Callback);

        void Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId);

    };
    typedef TSharedPtr<FEzTriggerGameSessionDomain> FEzTriggerGameSessionDomainPtr;
}
