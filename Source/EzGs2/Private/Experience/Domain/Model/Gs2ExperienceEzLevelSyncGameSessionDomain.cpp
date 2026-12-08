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

#include "Experience/Domain/Model/Gs2ExperienceEzLevelSyncGameSessionDomain.h"

namespace Gs2::UE5::Experience::Domain::Model
{

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Experience::Model::FEzAcquireAction>>> FEzLevelSyncGameSessionDomain::RevertAcquireActions() const
    {
        if (!Domain->RevertAcquireActions.IsValid())
        {
            return nullptr;
        }
        return [&]{
            auto Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::Experience::Model::FEzAcquireAction>>>();
            for (auto Value : *Domain->RevertAcquireActions) {
                Result->Add(
                    Gs2::UE5::Experience::Model::FEzAcquireAction::FromModel(
                        Value
                    )
                );
            }
            return Result;
        }();
    }

    TOptional<FString> FEzLevelSyncGameSessionDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzLevelSyncGameSessionDomain::UserId() const
    {
        return Domain->UserId();
    }

    TOptional<FString> FEzLevelSyncGameSessionDomain::ExperienceName() const
    {
        return Domain->ExperienceName;
    }

    FEzLevelSyncGameSessionDomain::FEzLevelSyncGameSessionDomain(
        Gs2::Experience::Domain::Model::FLevelSyncAccessTokenDomainPtr Domain,
        Gs2::UE5::Util::IGameSessionPtr GameSession,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        GameSession(GameSession),
        ConnectionValue(Connection)
    {

    }

    FEzLevelSyncGameSessionDomain::FSetLevelSyncTask::FSetLevelSyncTask(
        TSharedPtr<FEzLevelSyncGameSessionDomain> Self,
        TOptional<TArray<FString>> PropertyIds
    ): Self(Self), PropertyIds(PropertyIds)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzLevelSyncGameSessionDomain::FSetLevelSyncTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Experience::Domain::Model::FEzLevelSyncGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->Set(
                    MakeShared<Gs2::Experience::Request::FSetLevelSyncRequest>()
                        ->WithPropertyIds([&]{
                            auto Arr = MakeShared<TArray<FString>>();
                            if (!PropertyIds.IsSet()) {
                                return Arr;
                            }
                            for (auto Value : *PropertyIds) {
                                Arr->Add(Value);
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
                *Result = MakeShared<Gs2::UE5::Experience::Domain::Model::FEzLevelSyncGameSessionDomain>(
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

    TSharedPtr<FAsyncTask<FEzLevelSyncGameSessionDomain::FSetLevelSyncTask>> FEzLevelSyncGameSessionDomain::SetLevelSync(
        TOptional<TArray<FString>> PropertyIds
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FSetLevelSyncTask>>(
            this->AsShared(),
            PropertyIds
        );
    }

    FEzLevelSyncGameSessionDomain::FModelTask::FModelTask(
        TSharedPtr<FEzLevelSyncGameSessionDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzLevelSyncGameSessionDomain::FModelTask::Action(
        TSharedPtr<Gs2::UE5::Experience::Model::FEzLevelSyncPtr> Result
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
                *Result = Gs2::UE5::Experience::Model::FEzLevelSync::FromModel(Task->GetTask().Result());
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

    TSharedPtr<FAsyncTask<FEzLevelSyncGameSessionDomain::FModelTask>> FEzLevelSyncGameSessionDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FEzLevelSyncGameSessionDomain::Subscribe(TFunction<void(Gs2::UE5::Experience::Model::FEzLevelSyncPtr)> Callback)
    {
        return Domain->Subscribe(
            [Callback](Gs2::Experience::Model::FLevelSyncPtr Item)
            {
                Callback(Gs2::UE5::Experience::Model::FEzLevelSync::FromModel(Item));
            }
        );
    }

    void FEzLevelSyncGameSessionDomain::Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->Unsubscribe(
            CallbackId
        );
    }
}
