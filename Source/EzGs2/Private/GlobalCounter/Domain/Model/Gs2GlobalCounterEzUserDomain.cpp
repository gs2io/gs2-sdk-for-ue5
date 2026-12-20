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

#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzUserDomain.h"

namespace Gs2::UE5::GlobalCounter::Domain::Model
{

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Model::FEzAcquireAction>>> FEzUserDomain::AcquireActions() const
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

    TOptional<FString> FEzUserDomain::NextPageToken() const
    {
        return Domain->NextPageToken;
    }

    TOptional<FString> FEzUserDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzUserDomain::UserId() const
    {
        return Domain->UserId;
    }

    FEzUserDomain::FEzUserDomain(
        Gs2::GlobalCounter::Domain::Model::FUserDomainPtr Domain,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        ConnectionValue(Connection)
    {

    }

    Gs2::UE5::GlobalCounter::Domain::Model::FEzContributionDomainPtr FEzUserDomain::Contribution(
        const FString CounterName,
        const FString TargetId,
        const int64 Season
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Model::FEzContributionDomain>(
            Domain->Contribution(
                CounterName,
                TargetId,
                Season
            ),
            ConnectionValue
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Model::FEzReceivedRewardDomainPtr FEzUserDomain::ReceivedReward(
        const FString CounterName,
        const FString TargetId,
        const int64 Season
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Model::FEzReceivedRewardDomain>(
            Domain->ReceivedReward(
                CounterName,
                TargetId,
                Season
            ),
            ConnectionValue
        );
    }
}
