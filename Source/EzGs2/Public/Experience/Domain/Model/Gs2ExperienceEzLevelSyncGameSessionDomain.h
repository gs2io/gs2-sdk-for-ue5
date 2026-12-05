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

#pragma once

#include "CoreMinimal.h"
#include "Experience/Domain/Model/LevelSyncAccessToken.h"
#include "Experience/Model/Gs2ExperienceEzExperienceModel.h"
#include "Experience/Model/Gs2ExperienceEzThreshold.h"
#include "Experience/Model/Gs2ExperienceEzStatus.h"
#include "Experience/Model/Gs2ExperienceEzLevelSync.h"
#include "Experience/Model/Gs2ExperienceEzLevelSyncSetting.h"
#include "Experience/Model/Gs2ExperienceEzAcquireAction.h"
#include "Experience/Model/Gs2ExperienceEzAcquireActionRate.h"
#include "Experience/Model/Gs2ExperienceEzVerifyActionResult.h"
#include "Experience/Model/Gs2ExperienceEzConsumeActionResult.h"
#include "Experience/Model/Gs2ExperienceEzAcquireActionResult.h"
#include "Experience/Model/Gs2ExperienceEzTransactionResult.h"
#include "Gs2ExperienceEzLevelSyncGameSessionDomain.h"
#include "Core/EzTransactionGameSessionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::Experience::Domain::Model
{

    class EZGS2_API FEzLevelSyncGameSessionDomain final :
        public TSharedFromThis<FEzLevelSyncGameSessionDomain>
    {
        Gs2::Experience::Domain::Model::FLevelSyncAccessTokenDomainPtr Domain;
        Gs2::UE5::Util::IGameSessionPtr GameSession;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Experience::Model::FEzAcquireAction>>> RevertAcquireActions() const;
        TOptional<FString> NamespaceName() const;
        TOptional<FString> UserId() const;
        TOptional<FString> ExperienceName() const;

        FEzLevelSyncGameSessionDomain(
            Gs2::Experience::Domain::Model::FLevelSyncAccessTokenDomainPtr Domain,
            Gs2::UE5::Util::IGameSessionPtr GameSession,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        class EZGS2_API FSetLevelSyncTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Experience::Domain::Model::FEzLevelSyncGameSessionDomain>,
            public TSharedFromThis<FSetLevelSyncTask>
        {
            TSharedPtr<FEzLevelSyncGameSessionDomain> Self;
            TOptional<TArray<FString>> PropertyIds;

        public:
            explicit FSetLevelSyncTask(
                TSharedPtr<FEzLevelSyncGameSessionDomain> Self,
                TOptional<TArray<FString>> PropertyIds = TOptional<TArray<FString>>()
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::UE5::Experience::Domain::Model::FEzLevelSyncGameSessionDomain>> Result
            ) override;
        };
        friend FSetLevelSyncTask;

        TSharedPtr<FAsyncTask<FSetLevelSyncTask>> SetLevelSync(
            TOptional<TArray<FString>> PropertyIds = TOptional<TArray<FString>>()
        );

        class EZGS2_API FModelTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Experience::Model::FEzLevelSync>,
            public TSharedFromThis<FModelTask>
        {
            TSharedPtr<FEzLevelSyncGameSessionDomain> Self;

        public:
            explicit FModelTask(
                TSharedPtr<FEzLevelSyncGameSessionDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<Gs2::UE5::Experience::Model::FEzLevelSyncPtr> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        Gs2::Core::Domain::CallbackID Subscribe(TFunction<void(Gs2::UE5::Experience::Model::FEzLevelSyncPtr)> Callback);

        void Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId);

    };
    typedef TSharedPtr<FEzLevelSyncGameSessionDomain> FEzLevelSyncGameSessionDomainPtr;
}
