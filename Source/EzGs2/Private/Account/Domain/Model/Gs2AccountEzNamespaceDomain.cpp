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

#include "Account/Domain/Model/Gs2AccountEzNamespaceDomain.h"

namespace Gs2::UE5::Account::Domain::Model
{

    TOptional<FString> FEzNamespaceDomain::Status() const
    {
        return Domain->Status;
    }

    TOptional<FString> FEzNamespaceDomain::Url() const
    {
        return Domain->Url;
    }

    TOptional<FString> FEzNamespaceDomain::UploadToken() const
    {
        return Domain->UploadToken;
    }

    TOptional<FString> FEzNamespaceDomain::UploadUrl() const
    {
        return Domain->UploadUrl;
    }

    TOptional<FString> FEzNamespaceDomain::AuthorizationUrl() const
    {
        return Domain->AuthorizationUrl;
    }

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Account::Model::FEzBanStatus>>> FEzNamespaceDomain::BanStatuses() const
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

    TOptional<FString> FEzNamespaceDomain::Token() const
    {
        return Domain->Token;
    }

    TOptional<int64> FEzNamespaceDomain::Expire() const
    {
        return Domain->Expire;
    }

    TOptional<FString> FEzNamespaceDomain::NextPageToken() const
    {
        return Domain->NextPageToken;
    }

    TOptional<FString> FEzNamespaceDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    FEzNamespaceDomain::FEzNamespaceDomain(
        Gs2::Account::Domain::Model::FNamespaceDomainPtr Domain,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        ConnectionValue(Connection)
    {

    }

    FEzNamespaceDomain::FGetAuthorizationUrlTask::FGetAuthorizationUrlTask(
        TSharedPtr<FEzNamespaceDomain> Self,
        int32 Type
    ): Self(Self), Type(Type)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzNamespaceDomain::FGetAuthorizationUrlTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzNamespaceDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->GetAuthorizationUrl(
                    MakeShared<Gs2::Account::Request::FGetAuthorizationUrlRequest>()
                        ->WithType(Type)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzNamespaceDomain>(
                    Task->GetTask().Result(),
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

    TSharedPtr<FAsyncTask<FEzNamespaceDomain::FGetAuthorizationUrlTask>> FEzNamespaceDomain::GetAuthorizationUrl(
        int32 Type
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FGetAuthorizationUrlTask>>(
            this->AsShared(),
            Type
        );
    }

    FEzNamespaceDomain::FCreateTask::FCreateTask(
        TSharedPtr<FEzNamespaceDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzNamespaceDomain::FCreateTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->CreateAccount(
                    MakeShared<Gs2::Account::Request::FCreateAccountRequest>()
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>(
                    Task->GetTask().Result(),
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

    TSharedPtr<FAsyncTask<FEzNamespaceDomain::FCreateTask>> FEzNamespaceDomain::Create(
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FCreateTask>>(
            this->AsShared()
        );
    }

    FEzNamespaceDomain::FPreviewTakeOverTask::FPreviewTakeOverTask(
        TSharedPtr<FEzNamespaceDomain> Self,
        int32 Type,
        FString UserIdentifier,
        FString Password
    ): Self(Self), Type(Type), UserIdentifier(UserIdentifier), Password(Password)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzNamespaceDomain::FPreviewTakeOverTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->PreviewTakeOver(
                    MakeShared<Gs2::Account::Request::FPreviewTakeOverRequest>()
                        ->WithType(Type)
                        ->WithUserIdentifier(UserIdentifier)
                        ->WithPassword(Password)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>(
                    Task->GetTask().Result(),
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

    TSharedPtr<FAsyncTask<FEzNamespaceDomain::FPreviewTakeOverTask>> FEzNamespaceDomain::PreviewTakeOver(
        int32 Type,
        FString UserIdentifier,
        FString Password
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FPreviewTakeOverTask>>(
            this->AsShared(),
            Type,
            UserIdentifier,
            Password
        );
    }

    FEzNamespaceDomain::FPreviewTakeOverOpenIdConnectTask::FPreviewTakeOverOpenIdConnectTask(
        TSharedPtr<FEzNamespaceDomain> Self,
        int32 Type,
        FString IdToken
    ): Self(Self), Type(Type), IdToken(IdToken)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzNamespaceDomain::FPreviewTakeOverOpenIdConnectTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->PreviewTakeOverOpenIdConnect(
                    MakeShared<Gs2::Account::Request::FPreviewTakeOverOpenIdConnectRequest>()
                        ->WithType(Type)
                        ->WithIdToken(IdToken)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>(
                    Task->GetTask().Result(),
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

    TSharedPtr<FAsyncTask<FEzNamespaceDomain::FPreviewTakeOverOpenIdConnectTask>> FEzNamespaceDomain::PreviewTakeOverOpenIdConnect(
        int32 Type,
        FString IdToken
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FPreviewTakeOverOpenIdConnectTask>>(
            this->AsShared(),
            Type,
            IdToken
        );
    }

    FEzNamespaceDomain::FDoTakeOverTask::FDoTakeOverTask(
        TSharedPtr<FEzNamespaceDomain> Self,
        int32 Type,
        FString UserIdentifier,
        FString Password
    ): Self(Self), Type(Type), UserIdentifier(UserIdentifier), Password(Password)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzNamespaceDomain::FDoTakeOverTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->DoTakeOver(
                    MakeShared<Gs2::Account::Request::FDoTakeOverRequest>()
                        ->WithType(Type)
                        ->WithUserIdentifier(UserIdentifier)
                        ->WithPassword(Password)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>(
                    Task->GetTask().Result(),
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

    TSharedPtr<FAsyncTask<FEzNamespaceDomain::FDoTakeOverTask>> FEzNamespaceDomain::DoTakeOver(
        int32 Type,
        FString UserIdentifier,
        FString Password
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FDoTakeOverTask>>(
            this->AsShared(),
            Type,
            UserIdentifier,
            Password
        );
    }

    FEzNamespaceDomain::FDoTakeOverOpenIdConnectTask::FDoTakeOverOpenIdConnectTask(
        TSharedPtr<FEzNamespaceDomain> Self,
        int32 Type,
        FString IdToken
    ): Self(Self), Type(Type), IdToken(IdToken)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzNamespaceDomain::FDoTakeOverOpenIdConnectTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->DoTakeOverOpenIdConnect(
                    MakeShared<Gs2::Account::Request::FDoTakeOverOpenIdConnectRequest>()
                        ->WithType(Type)
                        ->WithIdToken(IdToken)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>(
                    Task->GetTask().Result(),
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

    TSharedPtr<FAsyncTask<FEzNamespaceDomain::FDoTakeOverOpenIdConnectTask>> FEzNamespaceDomain::DoTakeOverOpenIdConnect(
        int32 Type,
        FString IdToken
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FDoTakeOverOpenIdConnectTask>>(
            this->AsShared(),
            Type,
            IdToken
        );
    }

    Gs2::UE5::Account::Domain::Model::FEzAccountDomainPtr FEzNamespaceDomain::Account(
        const FString UserId
    ) const
    {
        return MakeShared<Gs2::UE5::Account::Domain::Model::FEzAccountDomain>(
            Domain->Account(
                UserId
            ),
            ConnectionValue
        );
    }

    Gs2::UE5::Account::Domain::Model::FEzAccountGameSessionDomainPtr FEzNamespaceDomain::Me(
        Gs2::UE5::Util::IGameSessionPtr GameSession
    ) const
    {
        return MakeShared<Gs2::UE5::Account::Domain::Model::FEzAccountGameSessionDomain>(
            Domain->AccessToken(
                GameSession->AccessToken()
            ),
            GameSession,
            ConnectionValue
        );
    }
}
