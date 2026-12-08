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

#include "Chat/Domain/Model/Gs2ChatEzPostBanDomain.h"

namespace Gs2::UE5::Chat::Domain::Model
{

    TOptional<FString> FEzPostBanDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzPostBanDomain::UserId() const
    {
        return Domain->UserId;
    }

    TOptional<FString> FEzPostBanDomain::PostBanName() const
    {
        return Domain->PostBanName;
    }

    FEzPostBanDomain::FEzPostBanDomain(
        Gs2::Chat::Domain::Model::FPostBanDomainPtr Domain,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        ConnectionValue(Connection)
    {

    }

    FEzPostBanDomain::FModelTask::FModelTask(
        TSharedPtr<FEzPostBanDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzPostBanDomain::FModelTask::Action(
        TSharedPtr<Gs2::UE5::Chat::Model::FEzPostBanPtr> Result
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
                *Result = Gs2::UE5::Chat::Model::FEzPostBan::FromModel(Task->GetTask().Result());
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

    TSharedPtr<FAsyncTask<FEzPostBanDomain::FModelTask>> FEzPostBanDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FEzPostBanDomain::Subscribe(TFunction<void(Gs2::UE5::Chat::Model::FEzPostBanPtr)> Callback)
    {
        return Domain->Subscribe(
            [Callback](Gs2::Chat::Model::FPostBanPtr Item)
            {
                Callback(Gs2::UE5::Chat::Model::FEzPostBan::FromModel(Item));
            }
        );
    }

    void FEzPostBanDomain::Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->Unsubscribe(
            CallbackId
        );
    }
}
