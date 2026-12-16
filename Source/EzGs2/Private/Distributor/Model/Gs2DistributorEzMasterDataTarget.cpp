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

#include "Distributor/Model/Gs2DistributorEzMasterDataTarget.h"

namespace Gs2::UE5::Distributor::Model
{

    TSharedPtr<FEzMasterDataTarget> FEzMasterDataTarget::WithService(
        const TOptional<FString> Service
    )
    {
        this->ServiceValue = Service;
        return SharedThis(this);
    }

    TSharedPtr<FEzMasterDataTarget> FEzMasterDataTarget::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }
    TOptional<FString> FEzMasterDataTarget::GetService() const
    {
        return ServiceValue;
    }
    TOptional<FString> FEzMasterDataTarget::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    Gs2::Distributor::Model::FMasterDataTargetPtr FEzMasterDataTarget::ToModel() const
    {
        return MakeShared<Gs2::Distributor::Model::FMasterDataTarget>()
            ->WithService(ServiceValue)
            ->WithNamespaceName(NamespaceNameValue);
    }

    TSharedPtr<FEzMasterDataTarget> FEzMasterDataTarget::FromModel(const Gs2::Distributor::Model::FMasterDataTargetPtr Model)
    {
        if (Model == nullptr)
        {
            return nullptr;
        }
        return MakeShared<FEzMasterDataTarget>()
            ->WithService(Model->GetService())
            ->WithNamespaceName(Model->GetNamespaceName());
    }
}