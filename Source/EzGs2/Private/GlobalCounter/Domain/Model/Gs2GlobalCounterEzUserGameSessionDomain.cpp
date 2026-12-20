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

#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzUserGameSessionDomain.h"

namespace Gs2::UE5::GlobalCounter::Domain::Model
{

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> FEzUserGameSessionDomain::AcquireActions() const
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

    TOptional<FString> FEzUserGameSessionDomain::NextPageToken() const
    {
        return Domain->NextPageToken;
    }

    TOptional<FString> FEzUserGameSessionDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzUserGameSessionDomain::UserId() const
    {
        return Domain->UserId();
    }

    FEzUserGameSessionDomain::FEzUserGameSessionDomain(
        Gs2::GlobalCounter::Domain::Model::FUserAccessTokenDomainPtr Domain,
        Gs2::UE5::Util::IGameSessionPtr GameSession,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        GameSession(GameSession),
        ConnectionValue(Connection)
    {

    }

    FEzUserGameSessionDomain::FReceiveRewardTask::FReceiveRewardTask(
        TSharedPtr<FEzUserGameSessionDomain> Self,
        FString CounterName,
        int64 Threshold,
        TOptional<FString> TargetId,
        TOptional<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzConfig>>> Config
    ): Self(Self), CounterName(CounterName), Threshold(Threshold), TargetId(TargetId), Config(Config)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzUserGameSessionDomain::FReceiveRewardTask::Action(
        TSharedPtr<TSharedPtr<Gs2::UE5::Core::Domain::FEzTransactionGameSessionDomain>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->ReceiveReward(
                    MakeShared<Gs2::GlobalCounter::Request::FReceiveRewardRequest>()
                        ->WithCounterName(CounterName)
                        ->WithTargetId(TargetId)
                        ->WithThreshold(Threshold)
                        ->WithConfig([&]{
                            auto Arr = MakeShared<TArray<TSharedPtr<Gs2::GlobalCounter::Model::FConfig>>>();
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

    TSharedPtr<FAsyncTask<FEzUserGameSessionDomain::FReceiveRewardTask>> FEzUserGameSessionDomain::ReceiveReward(
        FString CounterName,
        int64 Threshold,
        TOptional<FString> TargetId,
        TOptional<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzConfig>>> Config
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FReceiveRewardTask>>(
            this->AsShared(),
            CounterName,
            Threshold,
            TargetId,
            Config
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Iterator::FEzDescribeContributionsIteratorPtr FEzUserGameSessionDomain::Contributions(
        const TOptional<FString> CounterName
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Iterator::FEzDescribeContributionsIterator>(
            Domain,
            GameSession,
            ConnectionValue,
            CounterName
        );
    }

    Gs2::Core::Domain::CallbackID FEzUserGameSessionDomain::SubscribeContributions(TFunction<void()> Callback, const TOptional<FString> CounterName)
    {
        return Domain->SubscribeContributions(
            Callback, CounterName
        );
    }

    void FEzUserGameSessionDomain::UnsubscribeContributions(
            Gs2::Core::Domain::CallbackID CallbackId
            , const TOptional<FString> CounterName)
    {
        Domain->UnsubscribeContributions(
            CallbackId, CounterName
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Iterator::FEzDescribeReceivedRewardsIteratorPtr FEzUserGameSessionDomain::ReceivedRewards(
        const TOptional<FString> CounterName
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Iterator::FEzDescribeReceivedRewardsIterator>(
            Domain,
            GameSession,
            ConnectionValue,
            CounterName
        );
    }

    Gs2::Core::Domain::CallbackID FEzUserGameSessionDomain::SubscribeReceivedRewards(TFunction<void()> Callback, const TOptional<FString> CounterName)
    {
        return Domain->SubscribeReceivedRewards(
            Callback, CounterName
        );
    }

    void FEzUserGameSessionDomain::UnsubscribeReceivedRewards(
            Gs2::Core::Domain::CallbackID CallbackId
            , const TOptional<FString> CounterName)
    {
        Domain->UnsubscribeReceivedRewards(
            CallbackId, CounterName
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Model::FEzContributionGameSessionDomainPtr FEzUserGameSessionDomain::Contribution(
        const FString CounterName,
        const FString TargetId,
        const int64 Season
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Model::FEzContributionGameSessionDomain>(
            Domain->Contribution(
                CounterName,
                TargetId,
                Season
            ),
            GameSession,
            ConnectionValue
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Model::FEzReceivedRewardGameSessionDomainPtr FEzUserGameSessionDomain::ReceivedReward(
        const FString CounterName,
        const FString TargetId,
        const int64 Season
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Model::FEzReceivedRewardGameSessionDomain>(
            Domain->ReceivedReward(
                CounterName,
                TargetId,
                Season
            ),
            GameSession,
            ConnectionValue
        );
    }
}
