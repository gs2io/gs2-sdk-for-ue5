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

#include "Dictionary/Domain/Model/Gs2DictionaryEzUserDomain.h"

namespace Gs2::UE5::Dictionary::Domain::Model
{

    TSharedPtr<TArray<TSharedPtr<Gs2::UE5::Dictionary::Model::FEzAcquireAction>>> FEzUserDomain::RevertAcquireActions() const
    {
        if (!Domain->RevertAcquireActions.IsValid())
        {
            return nullptr;
        }
        return [&]{
            auto Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::Dictionary::Model::FEzAcquireAction>>>();
            for (auto Value : *Domain->RevertAcquireActions) {
                Result->Add(
                    Gs2::UE5::Dictionary::Model::FEzAcquireAction::FromModel(
                        Value
                    )
                );
            }
            return Result;
        }();
    }

    TOptional<FString> FEzUserDomain::NextPageToken() const
    {
        return Domain->NextPageToken;
    }

    TOptional<FString> FEzUserDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    TOptional<FString> FEzUserDomain::UserId() const
    {
        return Domain->UserId;
    }

    FEzUserDomain::FEzUserDomain(
        Gs2::Dictionary::Domain::Model::FUserDomainPtr Domain,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        ConnectionValue(Connection)
    {

    }

    Gs2::UE5::Dictionary::Domain::Model::FEzEntryDomainPtr FEzUserDomain::Entry(
        const FString EntryModelName
    ) const
    {
        return MakeShared<Gs2::UE5::Dictionary::Domain::Model::FEzEntryDomain>(
            Domain->Entry(
                EntryModelName
            ),
            ConnectionValue
        );
    }

    Gs2::UE5::Dictionary::Domain::Model::FEzLikeDomainPtr FEzUserDomain::Like(
        const FString EntryModelName
    ) const
    {
        return MakeShared<Gs2::UE5::Dictionary::Domain::Model::FEzLikeDomain>(
            Domain->Like(
                EntryModelName
            ),
            ConnectionValue
        );
    }
}
