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
#include "../Model/MatchSession.h"

namespace Gs2::SeasonRating::Result
{
    class GS2SEASONRATING_API FCreateMatchSessionResult final : public TSharedFromThis<FCreateMatchSessionResult>
    {
        TSharedPtr<Model::FMatchSession> ItemValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FCreateMatchSessionResult();
        FCreateMatchSessionResult(
            const FCreateMatchSessionResult& From
        );
        ~FCreateMatchSessionResult() = default;

        TSharedPtr<FCreateMatchSessionResult> WithItem(const TSharedPtr<Model::FMatchSession> Item);
        TSharedPtr<FCreateMatchSessionResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FMatchSession> GetItem() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FCreateMatchSessionResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FCreateMatchSessionResult, ESPMode::ThreadSafe> FCreateMatchSessionResultPtr;
}