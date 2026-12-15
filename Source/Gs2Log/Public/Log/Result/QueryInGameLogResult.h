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
#include "../Model/InGameLog.h"

namespace Gs2::Log::Result
{
    class GS2LOG_API FQueryInGameLogResult final : public TSharedFromThis<FQueryInGameLogResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FInGameLog>>> ItemsValue;
        TOptional<FString> NextPageTokenValue;
        TOptional<int64> TotalCountValue;
        TOptional<int64> ScanSizeValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FQueryInGameLogResult();
        FQueryInGameLogResult(
            const FQueryInGameLogResult& From
        );
        ~FQueryInGameLogResult() = default;

        TSharedPtr<FQueryInGameLogResult> WithItems(const TSharedPtr<TArray<TSharedPtr<Model::FInGameLog>>> Items);
        TSharedPtr<FQueryInGameLogResult> WithNextPageToken(const TOptional<FString> NextPageToken);
        TSharedPtr<FQueryInGameLogResult> WithTotalCount(const TOptional<int64> TotalCount);
        TSharedPtr<FQueryInGameLogResult> WithScanSize(const TOptional<int64> ScanSize);
        TSharedPtr<FQueryInGameLogResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FInGameLog>>> GetItems() const;
        TOptional<FString> GetNextPageToken() const;
        TOptional<int64> GetTotalCount() const;
        FString GetTotalCountString() const;
        TOptional<int64> GetScanSize() const;
        FString GetScanSizeString() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FQueryInGameLogResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FQueryInGameLogResult, ESPMode::ThreadSafe> FQueryInGameLogResultPtr;
}