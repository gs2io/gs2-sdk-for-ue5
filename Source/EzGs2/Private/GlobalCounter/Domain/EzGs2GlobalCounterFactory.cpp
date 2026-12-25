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

#include "Core/Gs2DomainServiceFactory.h"

#include "GlobalCounter/Domain/EzGs2GlobalCounter.h"

namespace Gs2::UE5::Core::Domain::ServiceFactory
{
    Gs2::UE5::GlobalCounter::Domain::FEzGs2GlobalCounterPtr CreateGlobalCounter(const Gs2::GlobalCounter::Domain::FGs2GlobalCounterDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection)
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::FEzGs2GlobalCounter>(Domain, Connection);
    }
}
