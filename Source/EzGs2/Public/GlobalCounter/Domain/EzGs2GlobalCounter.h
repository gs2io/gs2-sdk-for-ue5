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
#include "GlobalCounter/Domain/Gs2GlobalCounter.h"
#include "Util/Net/Gs2Connection.h"
#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzNamespaceDomain.h"

namespace Gs2::UE5::GlobalCounter::Domain
{

    class EZGS2_API FEzGs2GlobalCounter {
        Gs2::GlobalCounter::Domain::FGs2GlobalCounterDomainPtr Domain;
        Gs2::UE5::Util::FGs2ConnectionPtr ConnectionValue;

        public:

        FEzGs2GlobalCounter(
            Gs2::GlobalCounter::Domain::FGs2GlobalCounterDomainPtr Domain,
            Gs2::UE5::Util::FGs2ConnectionPtr Connection
        );

        Gs2::UE5::GlobalCounter::Domain::Model::FEzNamespaceDomainPtr Namespace(
            const FString NamespaceName
        ) const;
    };
    typedef TSharedPtr<FEzGs2GlobalCounter> FEzGs2GlobalCounterPtr;
}
