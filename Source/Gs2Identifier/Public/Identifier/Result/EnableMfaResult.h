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
#include "../Model/Password.h"

namespace Gs2::Identifier::Result
{
    class GS2IDENTIFIER_API FEnableMfaResult final : public TSharedFromThis<FEnableMfaResult>
    {
        TSharedPtr<Model::FPassword> ItemValue;
        TOptional<FString> ChallengeTokenValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FEnableMfaResult();
        FEnableMfaResult(
            const FEnableMfaResult& From
        );
        ~FEnableMfaResult() = default;

        TSharedPtr<FEnableMfaResult> WithItem(const TSharedPtr<Model::FPassword> Item);
        TSharedPtr<FEnableMfaResult> WithChallengeToken(const TOptional<FString> ChallengeToken);
        TSharedPtr<FEnableMfaResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FPassword> GetItem() const;
        TOptional<FString> GetChallengeToken() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FEnableMfaResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FEnableMfaResult, ESPMode::ThreadSafe> FEnableMfaResultPtr;
}