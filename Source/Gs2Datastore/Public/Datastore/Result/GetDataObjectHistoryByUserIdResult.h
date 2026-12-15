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
#include "Core/Model/ResultMetadata.h"
#include "../Model/DataObjectHistory.h"

namespace Gs2::Datastore::Result
{
    class GS2DATASTORE_API FGetDataObjectHistoryByUserIdResult final : public TSharedFromThis<FGetDataObjectHistoryByUserIdResult>
    {
        TSharedPtr<Model::FDataObjectHistory> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FGetDataObjectHistoryByUserIdResult();
        FGetDataObjectHistoryByUserIdResult(
            const FGetDataObjectHistoryByUserIdResult& From
        );
        ~FGetDataObjectHistoryByUserIdResult() = default;

        TSharedPtr<FGetDataObjectHistoryByUserIdResult> WithItem(const TSharedPtr<Model::FDataObjectHistory> Item);
        TSharedPtr<FGetDataObjectHistoryByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FDataObjectHistory> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FGetDataObjectHistoryByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FGetDataObjectHistoryByUserIdResult, ESPMode::ThreadSafe> FGetDataObjectHistoryByUserIdResultPtr;
}