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
#include "Exchange/Domain/Model/AwaitAccessToken.h"
#include "Exchange/Model/Gs2ExchangeEzRateModel.h"
#include "Exchange/Model/Gs2ExchangeEzIncrementalRateModel.h"
#include "Exchange/Model/Gs2ExchangeEzAwait.h"
#include "Exchange/Model/Gs2ExchangeEzConfig.h"
#include "Exchange/Model/Gs2ExchangeEzAcquireAction.h"
#include "Exchange/Model/Gs2ExchangeEzConsumeAction.h"
#include "Exchange/Model/Gs2ExchangeEzVerifyAction.h"
#include "Exchange/Model/Gs2ExchangeEzVerifyActionResult.h"
#include "Exchange/Model/Gs2ExchangeEzConsumeActionResult.h"
#include "Exchange/Model/Gs2ExchangeEzAcquireActionResult.h"
#include "Exchange/Model/Gs2ExchangeEzTransactionResult.h"
#include "Gs2ExchangeEzAwaitGameSessionDomain.h"
#include "Exchange/Domain/Iterator/Gs2ExchangeEzDescribeAwaitsIterator.h"
#include "Core/EzTransactionGameSessionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::Exchange::Domain::Model
{

    class EZGS2_API FEzAwaitGameSessionDomain final :
        public TSharedFromThis<FEzAwaitGameSessionDomain>
    {
        Gs2::Exchange::Domain::Model::FAwaitAccessTokenDomainPtr Domain;
        Gs2::UE5::Util::IGameSessionPtr GameSession;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Exchange::Model::FEzAcquireAction>>> RevertAcquireActions() const;
        TOptional<FString> NamespaceName() const;
        TOptional<FString> UserId() const;
        TOptional<FString> AwaitName() const;

        FEzAwaitGameSessionDomain(
            Gs2::Exchange::Domain::Model::FAwaitAccessTokenDomainPtr Domain,
            Gs2::UE5::Util::IGameSessionPtr GameSession,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        class EZGS2_API FAcquireTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>,
            public TSharedFromThis<FAcquireTask>
        {
            TSharedPtr<FEzAwaitGameSessionDomain> Self;

        public:
            explicit FAcquireTask(
                TSharedPtr<FEzAwaitGameSessionDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>> Result
            ) override;
        };
        friend FAcquireTask;

        TSharedPtr<FAsyncTask<FAcquireTask>> Acquire(
        );

        class EZGS2_API FCancelAwaitTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>,
            public TSharedFromThis<FCancelAwaitTask>
        {
            TSharedPtr<FEzAwaitGameSessionDomain> Self;
            TOptional<TArray<TSharedPtr<Gs2::UE5::Exchange::Model::FEzConfig>>> Config;

        public:
            explicit FCancelAwaitTask(
                TSharedPtr<FEzAwaitGameSessionDomain> Self,
                TOptional<TArray<TSharedPtr<Gs2::UE5::Exchange::Model::FEzConfig>>> Config = TOptional<TArray<TSharedPtr<Gs2::UE5::Exchange::Model::FEzConfig>>>()
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>> Result
            ) override;
        };
        friend FCancelAwaitTask;

        TSharedPtr<FAsyncTask<FCancelAwaitTask>> CancelAwait(
            TOptional<TArray<TSharedPtr<Gs2::UE5::Exchange::Model::FEzConfig>>> Config = TOptional<TArray<TSharedPtr<Gs2::UE5::Exchange::Model::FEzConfig>>>()
        );

        class EZGS2_API FDeleteAwaitTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Exchange::Domain::Model::FEzAwaitGameSessionDomain>,
            public TSharedFromThis<FDeleteAwaitTask>
        {
            TSharedPtr<FEzAwaitGameSessionDomain> Self;

        public:
            explicit FDeleteAwaitTask(
                TSharedPtr<FEzAwaitGameSessionDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::UE5::Exchange::Domain::Model::FEzAwaitGameSessionDomain>> Result
            ) override;
        };
        friend FDeleteAwaitTask;

        TSharedPtr<FAsyncTask<FDeleteAwaitTask>> DeleteAwait(
        );

        class EZGS2_API FModelTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Exchange::Model::FEzAwait>,
            public TSharedFromThis<FModelTask>
        {
            TSharedPtr<FEzAwaitGameSessionDomain> Self;

        public:
            explicit FModelTask(
                TSharedPtr<FEzAwaitGameSessionDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<Gs2::UE5::Exchange::Model::FEzAwaitPtr> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        Gs2::Core::Domain::CallbackID Subscribe(TFunction<void(Gs2::UE5::Exchange::Model::FEzAwaitPtr)> Callback);

        void Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId);

    };
    typedef TSharedPtr<FEzAwaitGameSessionDomain> FEzAwaitGameSessionDomainPtr;
}
