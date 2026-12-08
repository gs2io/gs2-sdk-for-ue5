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

#pragma once

#include "CoreMinimal.h"
#include "Friend/Domain/Model/BlackListAccessToken.h"
#include "Friend/Model/Gs2FriendEzProfile.h"
#include "Friend/Model/Gs2FriendEzBlackList.h"
#include "Friend/Model/Gs2FriendEzFollowUser.h"
#include "Friend/Model/Gs2FriendEzFriendUser.h"
#include "Friend/Model/Gs2FriendEzFriendRequest.h"
#include "Friend/Model/Gs2FriendEzPublicProfile.h"
#include "Gs2FriendEzBlackListGameSessionDomain.h"
#include "Friend/Domain/Iterator/Gs2FriendEzDescribeBlackListIterator.h"
#include "Core/EzTransactionGameSessionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::Core::Domain
{
    class FGs2Domain;
}

namespace Gs2::UE5::Friend::Domain::Model
{

    class EZGS2_API FEzBlackListGameSessionDomain final :
        public TSharedFromThis<FEzBlackListGameSessionDomain>
    {
        Gs2::Friend::Domain::Model::FBlackListAccessTokenDomainPtr Domain;
        Gs2::UE5::Util::IGameSessionPtr GameSession;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TOptional<FString> NamespaceName() const;
        TOptional<FString> UserId() const;

        FEzBlackListGameSessionDomain(
            Gs2::Friend::Domain::Model::FBlackListAccessTokenDomainPtr Domain,
            Gs2::UE5::Util::IGameSessionPtr GameSession,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        class EZGS2_API FApplyBlackListTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Core::Domain::FGs2Domain>,
            public TSharedFromThis<FApplyBlackListTask>
        {
            TSharedPtr<FEzBlackListGameSessionDomain> Self;

        public:
            explicit FApplyBlackListTask(
                TSharedPtr<FEzBlackListGameSessionDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::UE5::Core::Domain::FGs2Domain>> Result
            ) override;
        };
        friend FApplyBlackListTask;

        TSharedPtr<FAsyncTask<FApplyBlackListTask>> ApplyBlackList(
        );

        class EZGS2_API FRegisterBlackListTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Core::Domain::FGs2Domain>,
            public TSharedFromThis<FRegisterBlackListTask>
        {
            TSharedPtr<FEzBlackListGameSessionDomain> Self;
            FString TargetUserId;

        public:
            explicit FRegisterBlackListTask(
                TSharedPtr<FEzBlackListGameSessionDomain> Self,
                FString TargetUserId
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::UE5::Core::Domain::FGs2Domain>> Result
            ) override;
        };
        friend FRegisterBlackListTask;

        TSharedPtr<FAsyncTask<FRegisterBlackListTask>> RegisterBlackList(
            FString TargetUserId
        );

        class EZGS2_API FUnregisterBlackListTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Core::Domain::FGs2Domain>,
            public TSharedFromThis<FUnregisterBlackListTask>
        {
            TSharedPtr<FEzBlackListGameSessionDomain> Self;
            FString TargetUserId;

        public:
            explicit FUnregisterBlackListTask(
                TSharedPtr<FEzBlackListGameSessionDomain> Self,
                FString TargetUserId
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::UE5::Core::Domain::FGs2Domain>> Result
            ) override;
        };
        friend FUnregisterBlackListTask;

        TSharedPtr<FAsyncTask<FUnregisterBlackListTask>> UnregisterBlackList(
            FString TargetUserId
        );

        class EZGS2_API FModelTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Friend::Model::FEzBlackList>,
            public TSharedFromThis<FModelTask>
        {
            TSharedPtr<FEzBlackListGameSessionDomain> Self;

        public:
            explicit FModelTask(
                TSharedPtr<FEzBlackListGameSessionDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<Gs2::UE5::Friend::Model::FEzBlackListPtr> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        Gs2::Core::Domain::CallbackID Subscribe(TFunction<void(Gs2::UE5::Friend::Model::FEzBlackListPtr)> Callback);

        void Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId);

    };
    typedef TSharedPtr<FEzBlackListGameSessionDomain> FEzBlackListGameSessionDomainPtr;
}
