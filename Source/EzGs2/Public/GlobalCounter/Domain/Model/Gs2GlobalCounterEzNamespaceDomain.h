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
#include "GlobalCounter/Domain/Model/Namespace.h"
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
#include "Gs2GlobalCounterEzCounterModelDomain.h"
#include "GlobalCounter/Domain/Iterator/Gs2GlobalCounterEzDescribeCounterModelsIterator.h"
#include "Gs2GlobalCounterEzCounterDomain.h"
#include "Gs2GlobalCounterEzUserDomain.h"
#include "Gs2GlobalCounterEzUserDomain.h"
#include "Gs2GlobalCounterEzUserGameSessionDomain.h"
#include "Gs2GlobalCounterEzNamespaceDomain.h"
#include "Core/EzTransactionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::GlobalCounter::Domain::Model
{

    class EZGS2_API FEzNamespaceDomain final :
        public TSharedFromThis<FEzNamespaceDomain>
    {
        Gs2::GlobalCounter::Domain::Model::FNamespaceDomainPtr Domain;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TOptional<FString> Status() const;
        TOptional<FString> Url() const;
        TOptional<FString> UploadToken() const;
        TOptional<FString> UploadUrl() const;
        TOptional<FString> NextPageToken() const;
        TOptional<FString> NamespaceName() const;

        FEzNamespaceDomain(
            Gs2::GlobalCounter::Domain::Model::FNamespaceDomainPtr Domain,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        class EZGS2_API FGetCountersTask :
            public Gs2::Core::Util::TGs2Future<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterDomain>>>,
            public TSharedFromThis<FGetCountersTask>
        {
            TSharedPtr<FEzNamespaceDomain> Self;
            FString CounterName;
            TArray<FString> TargetIds;
            TOptional<int64> Season;

        public:
            explicit FGetCountersTask(
                TSharedPtr<FEzNamespaceDomain> Self,
                FString CounterName,
                TArray<FString> TargetIds,
                TOptional<int64> Season = TOptional<int64>()
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterDomain>>>> Result
            ) override;
        };
        friend FGetCountersTask;

        TSharedPtr<FAsyncTask<FGetCountersTask>> GetCounters(
            FString CounterName,
            TArray<FString> TargetIds,
            TOptional<int64> Season = TOptional<int64>()
        );

        Gs2::UE5::GlobalCounter::Domain::Iterator::FEzDescribeCounterModelsIteratorPtr CounterModels(
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeCounterModels(TFunction<void()> Callback);

        void UnsubscribeCounterModels(
                Gs2::Core::Domain::CallbackID CallbackId);

        Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterModelDomainPtr CounterModel(
            const FString CounterName
        ) const;

        Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterDomainPtr Counter(
            const FString CounterName,
            const FString TargetId,
            const int64 Season
        ) const;

        Gs2::UE5::GlobalCounter::Domain::Model::FEzUserDomainPtr User(
            const FString UserId
        ) const;

        Gs2::UE5::GlobalCounter::Domain::Model::FEzUserGameSessionDomainPtr Me(
            Gs2::UE5::Util::IGameSessionPtr GameSession
        ) const;

    };
    typedef TSharedPtr<FEzNamespaceDomain> FEzNamespaceDomainPtr;
}
