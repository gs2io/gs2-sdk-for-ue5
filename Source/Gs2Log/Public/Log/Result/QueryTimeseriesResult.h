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
#include "../Model/TimeseriesPoint.h"
#include "../Model/TimeseriesMetadata.h"

namespace Gs2::Log::Result
{
    class GS2LOG_API FQueryTimeseriesResult final : public TSharedFromThis<FQueryTimeseriesResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FTimeseriesPoint>>> ItemsValue;
        TSharedPtr<Model::FTimeseriesMetadata> TimeseriesMetadataValue;
        TOptional<FString> NextPageTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FQueryTimeseriesResult();
        FQueryTimeseriesResult(
            const FQueryTimeseriesResult& From
        );
        ~FQueryTimeseriesResult() = default;

        TSharedPtr<FQueryTimeseriesResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FTimeseriesPoint>>> Items);
        TSharedPtr<FQueryTimeseriesResult> WithTimeseriesMetadata(const TSharedPtr<Model::FTimeseriesMetadata> TimeseriesMetadata);
        TSharedPtr<FQueryTimeseriesResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FQueryTimeseriesResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FTimeseriesPoint>>> GetItems() const;
        TSharedPtr<Model::FTimeseriesMetadata> GetTimeseriesMetadata() const;
        TOptional<FString> GetNextPageToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FQueryTimeseriesResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FQueryTimeseriesResult, ESPMode::ThreadSafe> FQueryTimeseriesResultPtr;
}