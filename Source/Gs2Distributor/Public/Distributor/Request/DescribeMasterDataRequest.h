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
#include "Dom/JsonObject.h"
#include "../Model/MasterDataTarget.h"

namespace Gs2::Distributor::Request
{
    class FDescribeMasterDataRequest;

    class GS2DISTRIBUTOR_API FDescribeMasterDataRequest final : public TSharedFromThis<FDescribeMasterDataRequest>
    {
        TOptional<FString> ContextStackValue;
        TSharedPtr<TArray<TSharedPtr<Model::FMasterDataTarget>>> TargetsValue;
        TOptional<FString> PageTokenValue;
        
    public:
        
        FDescribeMasterDataRequest();
        FDescribeMasterDataRequest(
            const FDescribeMasterDataRequest& From
        );
        ~FDescribeMasterDataRequest() = default;

        TSharedPtr<FDescribeMasterDataRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FDescribeMasterDataRequest> WithTargets(const TSharedPtr<TArray<TSharedPtr<Model::FMasterDataTarget>>> Targets);
        TSharedPtr<FDescribeMasterDataRequest> WithPageToken(const TOptional<FString> PageToken);

        TOptional<FString> GetContextStack() const;TSharedPtr<TArray<TSharedPtr<Model::FMasterDataTarget>>> GetTargets() const;
        TOptional<FString> GetPageToken() const;

        static TSharedPtr<FDescribeMasterDataRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FDescribeMasterDataRequest> FDescribeMasterDataRequestPtr;
}