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
#include "../Model/SerialKey.h"

namespace Gs2::SerialKey::Result
{
    class GS2SERIALKEY_API FInvalidateSerialKeyResult final : public TSharedFromThis<FInvalidateSerialKeyResult>
    {
        TSharedPtr<Model::FSerialKey> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FInvalidateSerialKeyResult();
        FInvalidateSerialKeyResult(
            const FInvalidateSerialKeyResult& From
        );
        ~FInvalidateSerialKeyResult() = default;

        TSharedPtr<FInvalidateSerialKeyResult> WithItem(const TSharedPtr<Model::FSerialKey> Item);
        TSharedPtr<FInvalidateSerialKeyResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FSerialKey> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FInvalidateSerialKeyResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FInvalidateSerialKeyResult, ESPMode::ThreadSafe> FInvalidateSerialKeyResultPtr;
}