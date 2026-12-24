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
 *
 * deny overwrite
 */

#include "Account/Domain/Model/Gs2AccountEzAccountGameSessionDomain.h"

namespace Gs2::UE5::Account::Domain::Model
{

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Account::Model::FEzBanStatus>>> FEzAccountGameSessionDomain::BanStatuses() const
    {
        if (!Domain->BanStatuses.IsValid())
        {
            return nullptr;
        }
        return [&]{
            auto Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::Account::Model::FEzBanStatus>>>();
            for (auto Value : *Domain->BanStatuses) {
                Result->Add(
                    Gs2::UE5::Account::Model::FEzBanStatus::FromModel(
                        Value
                    )
                );
            }
            return Result;
        }();
    }

    TOptional<FString> FEzAccountGameSessionDomain::Body() const
    {
        return Domain->Body;
    }

    TOptional<FString> FEzAccountGameSessionDomain::Signature() const
    {
        return Domain->Signature;
    }

    TOptional<FString> FEzAccountGameSessionDomain::NextPageToken() const
    {
        return Domain->NextPageToken;
    }

    TOptional<FString> FEzAccountGameSessionDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzAccountGameSessionDomain::UserId() const
    {
        return Domain->UserId();
    }

    FEzAccountGameSessionDomain::FEzAccountGameSessionDomain(
        Gs2::Account::Domain::Model::FAccountAccessTokenDomainPtr Domain,
        Gs2::UE5::Util::IGameSessionPtr GameSession,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        GameSession(GameSession),
        ConnectionValue(Connection)
    {

    }

    FEzAccountGameSessionDomain::FRequestDeletionTask::FRequestDeletionTask(
        TSharedPtr<FEzAccountGameSessionDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzAccountGameSessionDomain::FRequestDeletionTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzAccountGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->RequestDeletion(
                    MakeShared<Gs2::Account::Request::FRequestDeletionRequest>()
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzAccountGameSessionDomain>(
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

    TSharedPtr<FAsyncTask<FEzAccountGameSessionDomain::FRequestDeletionTask>> FEzAccountGameSessionDomain::RequestDeletion(
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FRequestDeletionTask>>(
            this->AsShared()
        );
    }

    FEzAccountGameSessionDomain::FExecuteDeletionTask::FExecuteDeletionTask(
        TSharedPtr<FEzAccountGameSessionDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzAccountGameSessionDomain::FExecuteDeletionTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzAccountGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->ExecuteDeletion(
                    MakeShared<Gs2::Account::Request::FExecuteDeletionRequest>()
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzAccountGameSessionDomain>(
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

    TSharedPtr<FAsyncTask<FEzAccountGameSessionDomain::FExecuteDeletionTask>> FEzAccountGameSessionDomain::ExecuteDeletion(
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FExecuteDeletionTask>>(
            this->AsShared()
        );
    }

    FEzAccountGameSessionDomain::FIssueTakeOverCodeTask::FIssueTakeOverCodeTask(
        TSharedPtr<FEzAccountGameSessionDomain> Self,
        int32 Type
    ): Self(Self), Type(Type)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzAccountGameSessionDomain::FIssueTakeOverCodeTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzTakeOverGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->IssueTakeOverCode(
                    MakeShared<Gs2::Account::Request::FIssueTakeOverCodeRequest>()
                        ->WithType(Type)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzTakeOverGameSessionDomain>(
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

    TSharedPtr<FAsyncTask<FEzAccountGameSessionDomain::FIssueTakeOverCodeTask>> FEzAccountGameSessionDomain::IssueTakeOverCode(
        int32 Type
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FIssueTakeOverCodeTask>>(
            this->AsShared(),
            Type
        );
    }

    FEzAccountGameSessionDomain::FUpdateTakeOverSettingOpenIdConnectTask::FUpdateTakeOverSettingOpenIdConnectTask(
        TSharedPtr<FEzAccountGameSessionDomain> Self,
        int32 Type,
        FString IdToken,
        TOptional<FString> AuthorizationCode
    ): Self(Self), Type(Type), IdToken(IdToken), AuthorizationCode(AuthorizationCode)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzAccountGameSessionDomain::FUpdateTakeOverSettingOpenIdConnectTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzTakeOverGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->UpdateTakeOverOpenIdConnect(
                    MakeShared<Gs2::Account::Request::FUpdateTakeOverOpenIdConnectRequest>()
                        ->WithType(Type)
                        ->WithIdToken(IdToken)
                        ->WithAuthorizationCode(AuthorizationCode)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzTakeOverGameSessionDomain>(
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

    TSharedPtr<FAsyncTask<FEzAccountGameSessionDomain::FUpdateTakeOverSettingOpenIdConnectTask>> FEzAccountGameSessionDomain::UpdateTakeOverSettingOpenIdConnect(
        int32 Type,
        FString IdToken,
        TOptional<FString> AuthorizationCode
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FUpdateTakeOverSettingOpenIdConnectTask>>(
            this->AsShared(),
            Type,
            IdToken,
            AuthorizationCode
        );
    }

    FEzAccountGameSessionDomain::FDeleteTakeOverSettingTask::FDeleteTakeOverSettingTask(
        TSharedPtr<FEzAccountGameSessionDomain> Self,
        int32 Type
    ): Self(Self), Type(Type)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzAccountGameSessionDomain::FDeleteTakeOverSettingTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzTakeOverGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->DeleteTakeOver(
                    MakeShared<Gs2::Account::Request::FDeleteTakeOverRequest>()
                        ->WithType(Type)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzTakeOverGameSessionDomain>(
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

    TSharedPtr<FAsyncTask<FEzAccountGameSessionDomain::FDeleteTakeOverSettingTask>> FEzAccountGameSessionDomain::DeleteTakeOverSetting(
        int32 Type
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FDeleteTakeOverSettingTask>>(
            this->AsShared(),
            Type
        );
    }

    Gs2::UE5::Account::Domain::Iterator::FEzDescribeTakeOversIteratorPtr FEzAccountGameSessionDomain::TakeOvers(
    ) const
    {
        return MakeShared<Gs2::UE5::Account::Domain::Iterator::FEzDescribeTakeOversIterator>(
            Domain,
            GameSession,
            ConnectionValue
        );
    }

    Gs2::Core::Domain::CallbackID FEzAccountGameSessionDomain::SubscribeTakeOvers(TFunction<void()> Callback)
    {
        return Domain->SubscribeTakeOvers(
            Callback
        );
    }

    void FEzAccountGameSessionDomain::UnsubscribeTakeOvers(
            Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->UnsubscribeTakeOvers(
            CallbackId
        );
    }

    Gs2::UE5::Account::Domain::Iterator::FEzDescribePlatformIdsIteratorPtr FEzAccountGameSessionDomain::PlatformIds(
    ) const
    {
        return MakeShared<Gs2::UE5::Account::Domain::Iterator::FEzDescribePlatformIdsIterator>(
            Domain,
            GameSession,
            ConnectionValue
        );
    }

    Gs2::Core::Domain::CallbackID FEzAccountGameSessionDomain::SubscribePlatformIds(TFunction<void()> Callback)
    {
        return Domain->SubscribePlatformIds(
            Callback
        );
    }

    void FEzAccountGameSessionDomain::UnsubscribePlatformIds(
            Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->UnsubscribePlatformIds(
            CallbackId
        );
    }

    Gs2::UE5::Account::Domain::Model::FEzTakeOverGameSessionDomainPtr FEzAccountGameSessionDomain::TakeOver(
        const int32 Type
    ) const
    {
        return MakeShared<Gs2::UE5::Account::Domain::Model::FEzTakeOverGameSessionDomain>(
            Domain->TakeOver(
                Type
            ),
            GameSession,
            ConnectionValue
        );
    }

    Gs2::UE5::Account::Domain::Model::FEzPlatformIdGameSessionDomainPtr FEzAccountGameSessionDomain::PlatformId(
        const int32 Type
    ) const
    {
        return MakeShared<Gs2::UE5::Account::Domain::Model::FEzPlatformIdGameSessionDomain>(
            Domain->PlatformId(
                Type
            ),
            GameSession,
            ConnectionValue
        );
    }

    FEzAccountGameSessionDomain::FModelTask::FModelTask(
        TSharedPtr<FEzAccountGameSessionDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzAccountGameSessionDomain::FModelTask::Action(
        TSharedPtr<Gs2::UE5::Account::Model::FEzAccountPtr> Result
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
                *Result = Gs2::UE5::Account::Model::FEzAccount::FromModel(Task->GetTask().Result());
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

    TSharedPtr<FAsyncTask<FEzAccountGameSessionDomain::FModelTask>> FEzAccountGameSessionDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FEzAccountGameSessionDomain::Subscribe(TFunction<void(Gs2::UE5::Account::Model::FEzAccountPtr)> Callback)
    {
        return Domain->Subscribe(
            [Callback](Gs2::Account::Model::FAccountPtr Item)
            {
                Callback(Gs2::UE5::Account::Model::FEzAccount::FromModel(Item));
            }
        );
    }

    void FEzAccountGameSessionDomain::Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->Unsubscribe(
            CallbackId
        );
    }
}
