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
#include "../Model/FirebaseToken.h"

namespace Gs2::Gateway::Result
{
    class GS2GATEWAY_API FDeleteFirebaseTokenByUserIdResult final : public TSharedFromThis<FDeleteFirebaseTokenByUserIdResult>
    {
        TSharedPtr<Model::FFirebaseToken> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FDeleteFirebaseTokenByUserIdResult();
        FDeleteFirebaseTokenByUserIdResult(
            const FDeleteFirebaseTokenByUserIdResult& From
        );
        ~FDeleteFirebaseTokenByUserIdResult() = default;

        TSharedPtr<FDeleteFirebaseTokenByUserIdResult> WithItem(const TSharedPtr<Model::FFirebaseToken> Item);
        TSharedPtr<FDeleteFirebaseTokenByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FFirebaseToken> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FDeleteFirebaseTokenByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDeleteFirebaseTokenByUserIdResult, ESPMode::ThreadSafe> FDeleteFirebaseTokenByUserIdResultPtr;
}