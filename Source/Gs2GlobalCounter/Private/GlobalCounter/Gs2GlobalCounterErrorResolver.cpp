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

#include "GlobalCounter/Gs2GlobalCounterErrorResolver.h"

#include "Core/Model/Gs2ErrorResolver.h"
#include "GlobalCounter/Error/OutOfPeriodError.h"
#include "GlobalCounter/Error/PerUserLimitExceededError.h"
#include "GlobalCounter/Error/NotEnoughContributionError.h"
#include "GlobalCounter/Error/ThresholdNotReachedError.h"
#include "GlobalCounter/Error/RewardAlreadyReceivedError.h"

namespace Gs2::GlobalCounter
{
    namespace
    {
        [[maybe_unused]] const bool GRegistered = Core::Model::FGs2ErrorResolver::Register(
            TEXT("Gs2GlobalCounter"),
            &FGs2GlobalCounterErrorResolver::Resolve
        );
    }

    Core::Model::FGs2ErrorPtr FGs2GlobalCounterErrorResolver::Resolve(const FString& Method, Core::Model::FGs2ErrorPtr Source)
    {
        if (!Source.IsValid())
        {
            return Source;
        }
        Core::Model::FGs2ErrorPtr Resolved;
        if (Method == TEXT("IncreaseByUserId") || Method == TEXT("CountUpByUserId"))
        {
            if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("globalCounter.counter.outOfPeriod")))
            {
                Resolved = MakeShared<Gs2::GlobalCounter::Error::FOutOfPeriodError>(Source);
            }
            else if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("globalCounter.contribution.limitExceeded")))
            {
                Resolved = MakeShared<Gs2::GlobalCounter::Error::FPerUserLimitExceededError>(Source);
            }
        }
        else if (Method == TEXT("DecreaseByUserId"))
        {
            if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("globalCounter.counter.outOfPeriod")))
            {
                Resolved = MakeShared<Gs2::GlobalCounter::Error::FOutOfPeriodError>(Source);
            }
            else if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("globalCounter.contribution.notEnough")))
            {
                Resolved = MakeShared<Gs2::GlobalCounter::Error::FNotEnoughContributionError>(Source);
            }
        }
        else if (Method == TEXT("ReceiveReward") || Method == TEXT("ReceiveRewardByUserId"))
        {
            if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("globalCounter.reward.thresholdNotReached")))
            {
                Resolved = MakeShared<Gs2::GlobalCounter::Error::FThresholdNotReachedError>(Source);
            }
            else if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("globalCounter.contribution.notEnough")))
            {
                Resolved = MakeShared<Gs2::GlobalCounter::Error::FNotEnoughContributionError>(Source);
            }
            else if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("globalCounter.reward.alreadyReceived")))
            {
                Resolved = MakeShared<Gs2::GlobalCounter::Error::FRewardAlreadyReceivedError>(Source);
            }
        }
        else if (Method == TEXT("MarkReceivedByUserId"))
        {
            if (Core::Model::FGs2ErrorResolver::HasCode(Source, TEXT("globalCounter.reward.alreadyReceived")))
            {
                Resolved = MakeShared<Gs2::GlobalCounter::Error::FRewardAlreadyReceivedError>(Source);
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