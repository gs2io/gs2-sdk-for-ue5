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

#include "SeasonRating/Domain/Model/Gs2SeasonRatingEzReceivedSeasonRewardGameSessionDomain.h"

namespace Gs2::UE5::SeasonRating::Domain::Model
{

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzAcquireAction>>> FEzReceivedSeasonRewardGameSessionDomain::AcquireActions() const
    {
        if (!Domain->AcquireActions.IsValid())
        {
            return nullptr;
        }
        return [&]{
            auto Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzAcquireAction>>>();
            for (auto Value : *Domain->AcquireActions) {
                Result->Add(
                    Gs2::UE5::SeasonRating::Model::FEzAcquireAction::FromModel(
                        Value
                    )
                );
            }
            return Result;
        }();
    }

    TOptional<FString> FEzReceivedSeasonRewardGameSessionDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzReceivedSeasonRewardGameSessionDomain::UserId() const
    {
        return Domain->UserId();
    }

    TOptional<FString> FEzReceivedSeasonRewardGameSessionDomain::SeasonName() const
    {
        return Domain->SeasonName;
    }

    FEzReceivedSeasonRewardGameSessionDomain::FEzReceivedSeasonRewardGameSessionDomain(
        Gs2::SeasonRating::Domain::Model::FReceivedSeasonRewardAccessTokenDomainPtr Domain,
        Gs2::UE5::Util::IGameSessionPtr GameSession,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        GameSession(GameSession),
        ConnectionValue(Connection)
    {

    }

    FEzReceivedSeasonRewardGameSessionDomain::FReceiveSeasonRewardTask::FReceiveSeasonRewardTask(
        TSharedPtr<FEzReceivedSeasonRewardGameSessionDomain> Self,
        TOptional<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzConfig>>> Config
    ): Self(Self), Config(Config)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzReceivedSeasonRewardGameSessionDomain::FReceiveSeasonRewardTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->ReceiveSeasonReward(
                    MakeShared<Gs2::SeasonRating::Request::FReceiveSeasonRewardRequest>()
                        ->WithConfig([&]{
                            auto Arr = MakeShared<TArray<TSharedPtr<Gs2::SeasonRating::Model::FConfig>>>();
                            if (!Config.IsSet()) {
                                return Arr;
                            }
                            for (auto Value : *Config) {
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
                *Result = MakeShared<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>(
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

    TSharedPtr<FAsyncTask<FEzReceivedSeasonRewardGameSessionDomain::FReceiveSeasonRewardTask>> FEzReceivedSeasonRewardGameSessionDomain::ReceiveSeasonReward(
        TOptional<TArray<TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzConfig>>> Config
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FReceiveSeasonRewardTask>>(
            this->AsShared(),
            Config
        );
    }

    FEzReceivedSeasonRewardGameSessionDomain::FModelTask::FModelTask(
        TSharedPtr<FEzReceivedSeasonRewardGameSessionDomain> Self
    ): Self(Self)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzReceivedSeasonRewardGameSessionDomain::FModelTask::Action(
        TSharedPtr<Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonRewardPtr> Result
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
                *Result = Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonReward::FromModel(Task->GetTask().Result());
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

    TSharedPtr<FAsyncTask<FEzReceivedSeasonRewardGameSessionDomain::FModelTask>> FEzReceivedSeasonRewardGameSessionDomain::Model() {
        return Gs2::Core::Util::New<FAsyncTask<FModelTask>>(this->AsShared());
    }

    Gs2::Core::Domain::CallbackID FEzReceivedSeasonRewardGameSessionDomain::Subscribe(TFunction<void(Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonRewardPtr)> Callback)
    {
        return Domain->Subscribe(
            [Callback](Gs2::SeasonRating::Model::FReceivedSeasonRewardPtr Item)
            {
                Callback(Gs2::UE5::SeasonRating::Model::FEzReceivedSeasonReward::FromModel(Item));
            }
        );
    }

    void FEzReceivedSeasonRewardGameSessionDomain::Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->Unsubscribe(
            CallbackId
        );
    }
}
