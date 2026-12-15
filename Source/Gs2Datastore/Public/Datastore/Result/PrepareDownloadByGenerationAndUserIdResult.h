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
#include "../Model/DataObject.h"

namespace Gs2::Datastore::Result
{
    class GS2DATASTORE_API FPrepareDownloadByGenerationAndUserIdResult final : public TSharedFromThis<FPrepareDownloadByGenerationAndUserIdResult>
    {
        TSharedPtr<Model::FDataObject> ItemValue;
        TOptional<FString> FileUrlValue;
        TOptional<int64> ContentLengthValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FPrepareDownloadByGenerationAndUserIdResult();
        FPrepareDownloadByGenerationAndUserIdResult(
            const FPrepareDownloadByGenerationAndUserIdResult& From
        );
        ~FPrepareDownloadByGenerationAndUserIdResult() = default;

        TSharedPtr<FPrepareDownloadByGenerationAndUserIdResult> WithItem(const TSharedPtr<Model::FDataObject> Item);
        TSharedPtr<FPrepareDownloadByGenerationAndUserIdResult> WithFileUrl(const TOptional<FString> FileUrl);
        TSharedPtr<FPrepareDownloadByGenerationAndUserIdResult> WithContentLength(const TOptional<int64> ContentLength);
        TSharedPtr<FPrepareDownloadByGenerationAndUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FDataObject> GetItem() const;
        TOptional<FString> GetFileUrl() const;
        TOptional<int64> GetContentLength() const;
        FString GetContentLengthString() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FPrepareDownloadByGenerationAndUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FPrepareDownloadByGenerationAndUserIdResult, ESPMode::ThreadSafe> FPrepareDownloadByGenerationAndUserIdResultPtr;
}