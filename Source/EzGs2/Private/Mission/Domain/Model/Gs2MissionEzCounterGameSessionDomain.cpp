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

#include "Mission/Domain/Model/Gs2MissionEzCounterGameSessionDomain.h"

namespace Gs2::UE5::Mission::Domain::Model
{

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Mission::Model::FEzComplete>>> FEzCounterGameSessionDomain::ChangedCompletes() const
    {
        if (!Domain->ChangedCompletes.IsValid())
        {
            return nullptr;
        }
        return [&]{
            auto Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::Mission::Model::FEzComplete>>>();
            for (auto Value : *Domain->ChangedCompletes) {
                Result->Add(
                    Gs2::UE5::Mission::Model::FEzComplete::FromModel(
                        Value
                    )
                );
            }
            return Result;
        }();
    }

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Mission::Model::FEzCompletedMissionTask>>> FEzCounterGameSessionDomain::NewlyCompletedMissionTasks() const
    {
        if (!Domain->NewlyCompletedMissionTasks.IsValid())
        {
            return nullptr;
        }
        return [&]{
            auto Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::Mission::Model::FEzCompletedMissionTask>>>();
            for (auto Value : *Domain->NewlyCompletedMissionTasks) {
                Result->Add(
                    Gs2::UE5::Mission::Model::FEzCompletedMissionTask::FromModel(
                        Value
                    )
                );
            }
            return Result;
        }();
    }

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Mission::Model::FEzAcquireAction>>> FEzCounterGameSessionDomain::RevertAcquireActions() const
    {
        if (!Domain->RevertAcquireActions.IsValid())
        {
            return nullptr;
        }
        return [&]{
            auto Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::Mission::Model::FEzAcquireAction>>>();
            for (auto Value : *Domain->RevertAcquireActions) {
                Result->Add(
                    Gs2::UE5::Mission::Model::FEzAcquireAction::FromModel(
                        Value
                    )
                );
            }
            return Result;
        }();
    }

    TOptional<FString> FEzCounterGameSessionDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzCounterGameSessionDomain::UserId() const
    {
        return Domain->UserId();
    }

    TOptional<FString> FEzCounterGameSessionDomain::CounterName() const
    {
        return Domain->CounterName;
    }

    FEzCounterGameSessionDomain::FEzCounterGameSessionDomain(
        Gs2::Mission::Domain::Model::FCounterAccessTokenDomainPtr Domain,
        Gs2::UE5::Util::IGameSessionPtr GameSession,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        GameSession(GameSession),
        ConnectionValue(Connection)
    {

    }

    FEzCounterGameSessionDomain::FDecreaseCounterTask::FDecreaseCounterTask(
        TSharedPtr<FEzCounterGameSessionDomain> Self,
        int64 Value
    ): Self(Self), Value(Value)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzCounterGameSessionDomain::FDecreaseCounterTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Mission::Domain::Model::FEzCounterGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->Decrease(
                    MakeShared<Gs2::Mission::Request::FDecreaseCounterRequest>()
                        ->WithValue(Value)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Mission::Domain::Model::FEzCounterGameSessionDomain>(
                    Task->GetTask().Result(),
                    Self->GameSession,
                    Self->ConnectionValue
                );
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

    TSharedPtr<FAsyncTask<FEzCounterGameSessionDomain::FDecreaseCounterTask>> FEzCounterGameSessionDomain::DecreaseCounter(
        int64 Value
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FDecreaseCounterTask>>(
            this->AsShared(),
            Value
        );
    }

    FEzCounterGameSessionDomain::FResetCounterTask::FResetCounterTask(
        TSharedPtr<FEzCounterGameSessionDomain> Self,
        TArray<TSharedPtr<Gs2::UE5::Mission::Model::FEzScopedValue>> Scopes
    ): Self(Self), Scopes(Scopes)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzCounterGameSessionDomain::FResetCounterTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Mission::Domain::Model::FEzCounterGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->Reset(
                    MakeShared<Gs2::Mission::Request::FResetCounterRequest>()
                        ->WithScopes([&]{
                            auto Arr = MakeShared<TArray<TSharedPtr<Gs2::Mission::Model::FScopedValue>>>();
                            for (auto Value : Scopes) {
                                Arr->Add(Value->ToModel());
                            }
                            return Arr;
                        }())
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Mission::Domain::Model::FEzCounterGameSessionDomain>(
                    Task->GetTask().Result(),
                    Self->GameSession,
                    Self->ConnectionValue
                );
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

    TSharedPtr<FAsyncTask<FEzCounterGameSessionDomain::FResetCounterTask>> FEzCounterGameSessionDomain::ResetCounter(
        TArray<TSharedPtr<Gs2::UE5::Mission::Model::FEzScopedValue>> Scopes
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FResetCounterTask>>(
            this->AsShared(),
            Scopes
        );
    }

    FEzCounterGameSessionDomain::FDeleteCounterTask::FDeleteCounterTask(
        TSharedPtr<FEzCounterGameSessionDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzCounterGameSessionDomain::FDeleteCounterTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Mission::Domain::Model::FEzCounterGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->Delete(
                    MakeShared<Gs2::Mission::Request::FDeleteCounterRequest>()
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Mission::Domain::Model::FEzCounterGameSessionDomain>(
                    Task->GetTask().Result(),
                    Self->GameSession,
                    Self->ConnectionValue
                );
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

    TSharedPtr<FAsyncTask<FEzCounterGameSessionDomain::FDeleteCounterTask>> FEzCounterGameSessionDomain::DeleteCounter(
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteCounterTask>>(
            this->AsShared()
        );
    }

    FEzCounterGameSessionDomain::FModelTask::FModelTask(
        TSharedPtr<FEzCounterGameSessionDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzCounterGameSessionDomain::FModelTask::Action(
        TSharedPtr<Gs2::UE5::Mission::Model::FEzCounterPtr> Result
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
                *Result = Gs2::UE5::Mission::Model::FEzCounter::FromModel(Task->GetTask().Result());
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

    TSharedPtr<FAsyncTask<FEzCounterGameSessionDomain::FModelTask>> FEzCounterGameSessionDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FEzCounterGameSessionDomain::Subscribe(TFunction<void(Gs2::UE5::Mission::Model::FEzCounterPtr)> Callback)
    {
        return Domain->Subscribe(
            [Callback](Gs2::Mission::Model::FCounterPtr Item)
            {
                Callback(Gs2::UE5::Mission::Model::FEzCounter::FromModel(Item));
            }
        );
    }

    void FEzCounterGameSessionDomain::Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->Unsubscribe(
            CallbackId
        );
    }
}
