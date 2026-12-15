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

namespace Gs2::Identifier::Result
{
    class GS2IDENTIFIER_API FAttachGuardResult final : public TSharedFromThis<FAttachGuardResult>
    {
        TSharedPtr<TArray<FString>> ItemsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FAttachGuardResult();
        FAttachGuardResult(
            const FAttachGuardResult& From
        );
        ~FAttachGuardResult() = default;

        TSharedPtr<FAttachGuardResult> WithItems(const TSharedPtr<TArray<FString>> Items);
        TSharedPtr<FAttachGuardResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<FString>> GetItems() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FAttachGuardResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FAttachGuardResult, ESPMode::ThreadSafe> FAttachGuardResultPtr;
}