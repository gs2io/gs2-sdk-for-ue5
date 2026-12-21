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

#include "SeasonRating/Gs2SeasonRatingErrorResolver.h"

#include "Core/Model/Gs2ErrorResolver.h"
#include "SeasonRating/Error/SeasonNotEndedError.h"
#include "SeasonRating/Error/NotParticipatedError.h"
#include "SeasonRating/Error/RewardAlreadyReceivedError.h"
#include "SeasonRating/Error/NoRewardError.h"

namespace Gs2::SeasonRating
{
    namespace
    {
        [[maybe_unused]] const bool GRegistered = Core::Model::FGs2ErrorResolver::Register(
            TEXT("Gs2SeasonRating"),
            &FGs2SeasonRatingErrorResolver::Resolve
        );
    }

    Core::Model::FGs2ErrorPtr FGs2SeasonRatingErrorResolver::Resolve(const FString& Method, Core::Model::FGs2ErrorPtr Source)
    {
        if (!Source.IsValid())
        {
            return Source;
        }
        Core::Model::FGs2ErrorPtr Resolved;
        if (Method == TEXT("ReceiveSeasonReward") || Method == TEXT("ReceiveSeasonRewardByUserId"))
        {
            if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("seasonRating.reward.seasonNotEnded")))
            {
                Resolved = MakeShared<Gs2::SeasonRating::Error::FSeasonNotEndedError>(Source);
            }
            else if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("seasonRating.reward.notParticipated")))
            {
                Resolved = MakeShared<Gs2::SeasonRating::Error::FNotParticipatedError>(Source);
            }
            else if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("seasonRating.reward.alreadyReceived")))
            {
                Resolved = MakeShared<Gs2::SeasonRating::Error::FRewardAlreadyReceivedError>(Source);
            }
            else if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("seasonRating.reward.noReward")))
            {
                Resolved = MakeShared<Gs2::SeasonRating::Error::FNoRewardError>(Source);
            }
        }
        else if (Method == TEXT("MarkSeasonRewardReceivedByUserId"))
        {
            if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("seasonRating.reward.alreadyReceived")))
            {
                Resolved = MakeShared<Gs2::SeasonRating::Error::FRewardAlreadyReceivedError>(Source);
            }
        }
        if (!Resolved.IsValid())
        {
            return Source;
        }
        Resolved->SetMetadata(Source->GetMetadata());
        Resolved->SetResult(Source->GetResult());
        return Resolved;
    }
}