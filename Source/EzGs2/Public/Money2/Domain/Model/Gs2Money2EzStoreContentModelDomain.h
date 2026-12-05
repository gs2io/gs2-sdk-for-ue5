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
#include "Money2/Domain/Model/StoreContentModel.h"
#include "Money2/Model/Gs2Money2EzWallet.h"
#include "Money2/Model/Gs2Money2EzWalletSummary.h"
#include "Money2/Model/Gs2Money2EzDepositTransaction.h"
#include "Money2/Model/Gs2Money2EzSubscribeTransaction.h"
#include "Money2/Model/Gs2Money2EzSubscriptionStatus.h"
#include "Money2/Model/Gs2Money2EzStoreContentModel.h"
#include "Money2/Model/Gs2Money2EzAppleAppStoreContent.h"
#include "Money2/Model/Gs2Money2EzGooglePlayContent.h"
#include "Money2/Model/Gs2Money2EzAppleAppStoreSubscriptionContent.h"
#include "Money2/Model/Gs2Money2EzGooglePlaySubscriptionContent.h"
#include "Money2/Model/Gs2Money2EzAcquireAction.h"
#include "Gs2Money2EzStoreContentModelDomain.h"
#include "Money2/Domain/Iterator/Gs2Money2EzDescribeStoreContentModelsIterator.h"
#include "Core/EzTransactionDomain.h"
#include "Util/Net/GameSession.h"
#include "Util/Net/Gs2Connection.h"

namespace Gs2::UE5::Money2::Domain::Model
{

    class EZGS2_API FEzStoreContentModelDomain final :
        public TSharedFromThis<FEzStoreContentModelDomain>
    {
        Gs2::Money2::Domain::Model::FStoreContentModelDomainPtr Domain;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:
        TOptional<FString> NamespaceName() const;
        TOptional<FString> ContentName() const;

        FEzStoreContentModelDomain(
            Gs2::Money2::Domain::Model::FStoreContentModelDomainPtr Domain,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        class EZGS2_API FModelTask :
            public Gs2::Core::Util::TGs2Future<Gs2::UE5::Money2::Model::FEzStoreContentModel>,
            public TSharedFromThis<FModelTask>
        {
            TSharedPtr<FEzStoreContentModelDomain> Self;

        public:
            explicit FModelTask(
                TSharedPtr<FEzStoreContentModelDomain> Self
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<Gs2::UE5::Money2::Model::FEzStoreContentModelPtr> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        Gs2::Core::Domain::CallbackID Subscribe(TFunction<void(Gs2::UE5::Money2::Model::FEzStoreContentModelPtr)> Callback);

        void Unsubscribe(Gs2::Core::Domain::CallbackID CallbackId);

    };
    typedef TSharedPtr<FEzStoreContentModelDomain> FEzStoreContentModelDomainPtr;
}
