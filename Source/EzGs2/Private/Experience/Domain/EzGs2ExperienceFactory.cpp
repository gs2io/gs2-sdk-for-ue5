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

#include "Experience/Domain/EzGs2Experience.h"

namespace Gs2::UE5::Core::Domain::ServiceFactory
{
    Gs2::UE5::Experience::Domain::FEzGs2ExperiencePtr CreateExperience(const Gs2::Experience::Domain::FGs2ExperienceDomainPtr& Domain, const Gs2::UE5::Util::FGs2ConnectionPtr& Connection)
    {
        return MakeShared<Gs2::UE5::Experience::Domain::FEzGs2Experience>(Domain, Connection);
    }
}
