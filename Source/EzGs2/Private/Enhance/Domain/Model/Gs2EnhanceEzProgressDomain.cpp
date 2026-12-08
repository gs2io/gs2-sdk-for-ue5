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

#include "Enhance/Domain/Model/Gs2EnhanceEzProgressDomain.h"

namespace Gs2::UE5::Enhance::Domain::Model
{

    TOptional<int64> FEzProgressDomain::AcquireExperience() const
    {
        return Domain->AcquireExperience;
    }

    TOptional<float> FEzProgressDomain::BonusRate() const
    {
        return Domain->BonusRate;
    }

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Enhance::Model::FEzAcquireAction>>> FEzProgressDomain::RevertAcquireActions() const
    {
        if (!Domain->RevertAcquireActions.IsValid())
        {
            return nullptr;
        }
        return [&]{
            auto Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::Enhance::Model::FEzAcquireAction>>>();
            for (auto Value : *Domain->RevertAcquireActions) {
                Result->Add(
                    Gs2::UE5::Enhance::Model::FEzAcquireAction::FromModel(
                        Value
                    )
                );
            }
            return Result;
        }();
    }

    TOptional<FString> FEzProgressDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzProgressDomain::UserId() const
    {
        return Domain->UserId;
    }

    FEzProgressDomain::FEzProgressDomain(
        Gs2::Enhance::Domain::Model::FProgressDomainPtr Domain,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        ConnectionValue(Connection)
    {

    }

    FEzProgressDomain::FModelTask::FModelTask(
        TSharedPtr<FEzProgressDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzProgressDomain::FModelTask::Action(
        TSharedPtr<Gs2::UE5::Enhance::Model::FEzProgressPtr> Result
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
                *Result = Gs2::UE5::Enhance::Model::FEzProgress::FromModel(Task->GetTask().Result());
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

    TSharedPtr<FAsyncTask<FEzProgressDomain::FModelTask>> FEzProgressDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FEzProgressDomain::Subscribe(TFunction<void(Gs2::UE5::Enhance::Model::FEzProgressPtr)> Callback)
    {
        return Domain->Subscribe(
            [Callback](Gs2::Enhance::Model::FProgressPtr Item)
            {
                Callback(Gs2::UE5::Enhance::Model::FEzProgress::FromModel(Item));
            }
        );
    }

    void FEzProgressDomain::Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->Unsubscribe(
            CallbackId
        );
    }
}
