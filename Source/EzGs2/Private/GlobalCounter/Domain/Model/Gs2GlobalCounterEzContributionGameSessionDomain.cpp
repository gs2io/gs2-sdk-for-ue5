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

#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzContributionGameSessionDomain.h"

namespace Gs2::UE5::GlobalCounter::Domain::Model
{

    TOptional<FString> FEzContributionGameSessionDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzContributionGameSessionDomain::UserId() const
    {
        return Domain->UserId();
    }

    TOptional<FString> FEzContributionGameSessionDomain::CounterName() const
    {
        return Domain->CounterName;
    }

    TOptional<FString> FEzContributionGameSessionDomain::TargetId() const
    {
        return Domain->TargetId;
    }

    TOptional<int64> FEzContributionGameSessionDomain::Season() const
    {
        return Domain->Season;
    }

    FEzContributionGameSessionDomain::FEzContributionGameSessionDomain(
        Gs2::GlobalCounter::Domain::Model::FContributionAccessTokenDomainPtr Domain,
        Gs2::UE5::Util::IGameSessionPtr GameSession,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        GameSession(GameSession),
        ConnectionValue(Connection)
    {

    }

    FEzContributionGameSessionDomain::FModelTask::FModelTask(
        TSharedPtr<FEzContributionGameSessionDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzContributionGameSessionDomain::FModelTask::Action(
        TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzContributionPtr> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->Model();
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = Gs2::UE5::GlobalCounter::Model::FEzContribution::FromModel(Task->GetTask().Result());
                Task->EnsureCompletion();
                return nullptr;
            },
            nullptr
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            Future->EnsureCompletion();
            return Future->GetTask().Error();
        }
        Future->EnsureCompletion();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FEzContributionGameSessionDomain::FModelTask>> FEzContributionGameSessionDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FEzContributionGameSessionDomain::Subscribe(TFunction<void(Gs2::UE5::GlobalCounter::Model::FEzContributionPtr)> Callback)
    {
        return Domain->Subscribe(
            [Callback](Gs2::GlobalCounter::Model::FContributionPtr Item)
            {
                Callback(Gs2::UE5::GlobalCounter::Model::FEzContribution::FromModel(Item));
            }
        );
    }

    void FEzContributionGameSessionDomain::Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->Unsubscribe(
            CallbackId
        );
    }
}
