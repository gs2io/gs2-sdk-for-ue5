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

#include "SeasonRating/Domain/Model/Gs2SeasonRatingEzUserGameSessionDomain.h"

namespace Gs2::UE5::SeasonRating::Domain::Model
{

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
        Gs2::SeasonRating::Domain::Model::FUserAccessTokenDomainPtr Domain,
        Gs2::UE5::Util::IGameSessionPtr GameSession,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        GameSession(GameSession),
        ConnectionValue(Connection)
    {

    }

    Gs2::UE5::SeasonRating::Domain::Iterator::FEzDescribeParticipationsIteratorPtr FEzUserGameSessionDomain::Participations(
    ) const
    {
        return MakeShared<Gs2::UE5::SeasonRating::Domain::Iterator::FEzDescribeParticipationsIterator>(
            Domain,
            GameSession,
            ConnectionValue
        );
    }

    Gs2::Core::Domain::CallbackID FEzUserGameSessionDomain::SubscribeParticipations(TFunction<void()> Callback)
    {
        return Domain->SubscribeParticipations(
            Callback
        );
    }

    void FEzUserGameSessionDomain::UnsubscribeParticipations(
            Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->UnsubscribeParticipations(
            CallbackId
        );
    }

    Gs2::UE5::SeasonRating::Domain::Iterator::FEzDescribeReceivedSeasonRewardsIteratorPtr FEzUserGameSessionDomain::ReceivedSeasonRewards(
    ) const
    {
        return MakeShared<Gs2::UE5::SeasonRating::Domain::Iterator::FEzDescribeReceivedSeasonRewardsIterator>(
            Domain,
            GameSession,
            ConnectionValue
        );
    }

    Gs2::Core::Domain::CallbackID FEzUserGameSessionDomain::SubscribeReceivedSeasonRewards(TFunction<void()> Callback)
    {
        return Domain->SubscribeReceivedSeasonRewards(
            Callback
        );
    }

    void FEzUserGameSessionDomain::UnsubscribeReceivedSeasonRewards(
            Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->UnsubscribeReceivedSeasonRewards(
            CallbackId
        );
    }

    Gs2::UE5::SeasonRating::Domain::Model::FEzBallotGameSessionDomainPtr FEzUserGameSessionDomain::Ballot(
        const FString SeasonName,
        const FString SessionName,
        const int32 NumberOfPlayer,
        const FString KeyId
    ) const
    {
        return MakeShared<Gs2::UE5::SeasonRating::Domain::Model::FEzBallotGameSessionDomain>(
            Domain->Ballot(
                SeasonName,
                SessionName,
                NumberOfPlayer,
                KeyId
            ),
            GameSession,
            ConnectionValue
        );
    }

    Gs2::UE5::SeasonRating::Domain::Model::FEzParticipationGameSessionDomainPtr FEzUserGameSessionDomain::Participation(
        const FString SeasonName
    ) const
    {
        return MakeShared<Gs2::UE5::SeasonRating::Domain::Model::FEzParticipationGameSessionDomain>(
            Domain->Participation(
                SeasonName
            ),
            GameSession,
            ConnectionValue
        );
    }

    Gs2::UE5::SeasonRating::Domain::Model::FEzReceivedSeasonRewardGameSessionDomainPtr FEzUserGameSessionDomain::ReceivedSeasonReward(
        const FString SeasonName
    ) const
    {
        return MakeShared<Gs2::UE5::SeasonRating::Domain::Model::FEzReceivedSeasonRewardGameSessionDomain>(
            Domain->ReceivedSeasonReward(
                SeasonName
            ),
            GameSession,
            ConnectionValue
        );
    }
}
