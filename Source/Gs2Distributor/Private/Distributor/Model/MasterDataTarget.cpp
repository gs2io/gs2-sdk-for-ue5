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

#include "Distributor/Model/MasterDataTarget.h"

namespace Gs2::Distributor::Model
{
    FMasterDataTarget::FMasterDataTarget():
        ServiceValue(TOptional<FString>()),
        NamespaceNameValue(TOptional<FString>())
    {
    }

    FMasterDataTarget::FMasterDataTarget(
        const FMasterDataTarget& From
    ):
        ServiceValue(From.ServiceValue),
        NamespaceNameValue(From.NamespaceNameValue)
    {
    }

    TSharedPtr<FMasterDataTarget> FMasterDataTarget::WithService(
        const TOptional<FString> Service
    )
    {
        this->ServiceValue = Service;
        return SharedThis(this);
    }

    TSharedPtr<FMasterDataTarget> FMasterDataTarget::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }
    TOptional<FString> FMasterDataTarget::GetService() const
    {
        return ServiceValue;
    }
    TOptional<FString> FMasterDataTarget::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TSharedPtr<FMasterDataTarget> FMasterDataTarget::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FMasterDataTarget>()
            ->WithService(Data->HasField(ANSI_TO_TCHAR("service")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("service"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithNamespaceName(Data->HasField(ANSI_TO_TCHAR("namespaceName")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("namespaceName"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FMasterDataTarget::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ServiceValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("service"), ServiceValue.GetValue());
        }
        if (NamespaceNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("namespaceName"), NamespaceNameValue.GetValue());
        }
        return JsonRootObject;
    }

    FString FMasterDataTarget::TypeName = "MasterDataTarget";
}