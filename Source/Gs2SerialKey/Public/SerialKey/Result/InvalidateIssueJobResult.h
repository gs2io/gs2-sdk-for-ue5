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
#include "../Model/IssueJob.h"

namespace Gs2::SerialKey::Result
{
    class GS2SERIALKEY_API FInvalidateIssueJobResult final : public TSharedFromThis<FInvalidateIssueJobResult>
    {
        TSharedPtr<Model::FIssueJob> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FInvalidateIssueJobResult();
        FInvalidateIssueJobResult(
            const FInvalidateIssueJobResult& From
        );
        ~FInvalidateIssueJobResult() = default;

        TSharedPtr<FInvalidateIssueJobResult> WithItem(const TSharedPtr<Model::FIssueJob> Item);
        TSharedPtr<FInvalidateIssueJobResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FIssueJob> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FInvalidateIssueJobResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FInvalidateIssueJobResult, ESPMode::ThreadSafe> FInvalidateIssueJobResultPtr;
}