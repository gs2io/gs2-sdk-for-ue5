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

#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzReceivedRewardGameSessionDomain.h"

namespace Gs2::UE5::GlobalCounter::Domain::Model
{

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> FEzReceivedRewardGameSessionDomain::AcquireActions() const
    {
        if (!Domain->AcquireActions.IsValid())
        {
            return nullptr;
        }
        return [&]{
            auto Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>>();
            for (auto Value : *Domain->AcquireActions) {
                Result->Add(
                    Gs2::UE5::GlobalCounter::Model::FEzAcquireAction::FromModel(
                        Value
                    )
                );
            }
            return Result;
        }();
    }

    TOptional<FString> FEzReceivedRewardGameSessionDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzReceivedRewardGameSessionDomain::UserId() const
    {
        return Domain->UserId();
    }

    TOptional<FString> FEzReceivedRewardGameSessionDomain::CounterName() const
    {
        return Domain->CounterName;
    }

    TOptional<FString> FEzReceivedRewardGameSessionDomain::TargetId() const
    {
        return Domain->TargetId;
    }

    TOptional<int64> FEzReceivedRewardGameSessionDomain::Season() const
    {
        return Domain->Season;
    }

    FEzReceivedRewardGameSessionDomain::FEzReceivedRewardGameSessionDomain(
        Gs2::GlobalCounter::Domain::Model::FReceivedRewardAccessTokenDomainPtr Domain,
        Gs2::UE5::Util::IGameSessionPtr GameSession,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        GameSession(GameSession),
        ConnectionValue(Connection)
    {

    }

    FEzReceivedRewardGameSessionDomain::FModelTask::FModelTask(
        TSharedPtr<FEzReceivedRewardGameSessionDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzReceivedRewardGameSessionDomain::FModelTask::Action(
        TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzReceivedRewardPtr> Result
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
                *Result = Gs2::UE5::GlobalCounter::Model::FEzReceivedReward::FromModel(Task->GetTask().Result());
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

    TSharedPtr<FAsyncTask<FEzReceivedRewardGameSessionDomain::FModelTask>> FEzReceivedRewardGameSessionDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FEzReceivedRewardGameSessionDomain::Subscribe(TFunction<void(Gs2::UE5::GlobalCounter::Model::FEzReceivedRewardPtr)> Callback)
    {
        return Domain->Subscribe(
            [Callback](Gs2::GlobalCounter::Model::FReceivedRewardPtr Item)
            {
                Callback(Gs2::UE5::GlobalCounter::Model::FEzReceivedReward::FromModel(Item));
            }
        );
    }

    void FEzReceivedRewardGameSessionDomain::Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->Unsubscribe(
            CallbackId
        );
    }
}
