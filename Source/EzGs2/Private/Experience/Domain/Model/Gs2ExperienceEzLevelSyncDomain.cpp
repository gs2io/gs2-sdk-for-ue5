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

#include "Experience/Domain/Model/Gs2ExperienceEzLevelSyncDomain.h"

namespace Gs2::UE5::Experience::Domain::Model
{

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Experience::Model::FEzAcquireAction>>> FEzLevelSyncDomain::RevertAcquireActions() const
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

    TOptional<FString> FEzLevelSyncDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzLevelSyncDomain::UserId() const
    {
        return Domain->UserId;
    }

    TOptional<FString> FEzLevelSyncDomain::ExperienceName() const
    {
        return Domain->ExperienceName;
    }

    FEzLevelSyncDomain::FEzLevelSyncDomain(
        Gs2::Experience::Domain::Model::FLevelSyncDomainPtr Domain,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        ConnectionValue(Connection)
    {

    }

    FEzLevelSyncDomain::FModelTask::FModelTask(
        TSharedPtr<FEzLevelSyncDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzLevelSyncDomain::FModelTask::Action(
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

    TSharedPtr<FAsyncTask<FEzLevelSyncDomain::FModelTask>> FEzLevelSyncDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FEzLevelSyncDomain::Subscribe(TFunction<void(Gs2::UE5::Experience::Model::FEzLevelSyncPtr)> Callback)
    {
        return Domain->Subscribe(
            [Callback](Gs2::Experience::Model::FLevelSyncPtr Item)
            {
                Callback(Gs2::UE5::Experience::Model::FEzLevelSync::FromModel(Item));
            }
        );
    }

    void FEzLevelSyncDomain::Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->Unsubscribe(
            CallbackId
        );
    }
}
