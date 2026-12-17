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
#include "Version/Domain/Model/UserAccessToken.h"
#include "Version/Model/Gs2VersionEzVersion.h"
#include "Version/Model/Gs2VersionEzVersionModel.h"
#include "Version/Model/Gs2VersionEzAcceptVersion.h"
#include "Version/Model/Gs2VersionEzStatus.h"
#include "Version/Model/Gs2VersionEzMaintenance.h"
#include "Version/Model/Gs2VersionEzTargetVersion.h"
#include "Gs2VersionEzAcceptVersionGameSessionDomain.h"
#include "Version/Domain/Iterator/Gs2VersionEzDescribeAcceptVersionsIterator.h"
#include "Gs2VersionEzCheckerGameSessionDomain.h"
#include "Gs2VersionEzUserGameSessionDomain.h"
#include "Core/EzTransactionGameSessionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::Version::Domain::Model
{

    class EZGS2_API FEzUserGameSessionDomain final :
        public TSharedFromThis<FEzUserGameSessionDomain>
    {
        Gs2::Version::Domain::Model::FUserAccessTokenDomainPtr Domain;
        Gs2::UE5::Util::IGameSessionPtr GameSession;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TOptional<FString> Body() const;
        TOptional<FString> Signature() const;
        TOptional<FString> NextPageToken() const;
        TOptional<FString> NamespaceName() const;
        TOptional<FString> UserId() const;

        FEzUserGameSessionDomain(
            Gs2::Version::Domain::Model::FUserAccessTokenDomainPtr Domain,
            Gs2::UE5::Util::IGameSessionPtr GameSession,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        Gs2::UE5::Version::Domain::Iterator::FEzDescribeAcceptVersionsIteratorPtr AcceptVersions(
        ) const;

        Gs2::Core::Domain::CallbackID SubscribeAcceptVersions(TFunction<void()> Callback);

        void UnsubscribeAcceptVersions(
                Gs2::Core::Domain::CallbackID CallbackId);

        Gs2::UE5::Version::Domain::Model::FEzAcceptVersionGameSessionDomainPtr AcceptVersion(
            const FString VersionName
        ) const;

        Gs2::UE5::Version::Domain::Model::FEzCheckerGameSessionDomainPtr Checker(
        ) const;

    };
    typedef TSharedPtr<FEzUserGameSessionDomain> FEzUserGameSessionDomainPtr;
}
