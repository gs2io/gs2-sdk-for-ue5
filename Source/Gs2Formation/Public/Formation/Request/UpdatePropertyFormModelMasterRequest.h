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
#include "../Model/SlotModel.h"

namespace Gs2::Formation::Request
{
    class FUpdatePropertyFormModelMasterRequest;

    class GS2FORMATION_API FUpdatePropertyFormModelMasterRequest final : public TSharedFromThis<FUpdatePropertyFormModelMasterRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> PropertyFormModelNameValue;
        TOptional<FString> DescriptionValue;
        TOptional<FString> MetadataValue;
        TSharedPtr<TArray<TSharedPtr<Model::FSlotModel>>> SlotsValue;
        TOptional<FString> EnableUniquePropertyIdValue;
        TOptional<FString> UniquePropertyIdRegexValue;
        
    public:
        
        FUpdatePropertyFormModelMasterRequest();
        FUpdatePropertyFormModelMasterRequest(
            const FUpdatePropertyFormModelMasterRequest& From
        );
        ~FUpdatePropertyFormModelMasterRequest() = default;

        TSharedPtr<FUpdatePropertyFormModelMasterRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FUpdatePropertyFormModelMasterRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FUpdatePropertyFormModelMasterRequest> WithPropertyFormModelName(const TOptional<FString> PropertyFormModelName);
        TSharedPtr<FUpdatePropertyFormModelMasterRequest> WithDescription(const TOptional<FString> Description);
        TSharedPtr<FUpdatePropertyFormModelMasterRequest> WithMetadata(const TOptional<FString> Metadata);
        TSharedPtr<FUpdatePropertyFormModelMasterRequest> WithSlots(const TSharedPtr<TArray<TSharedPtr<Model::FSlotModel>>> Slots);
        TSharedPtr<FUpdatePropertyFormModelMasterRequest> WithEnableUniquePropertyId(const TOptional<FString> EnableUniquePropertyId);
        TSharedPtr<FUpdatePropertyFormModelMasterRequest> WithUniquePropertyIdRegex(const TOptional<FString> UniquePropertyIdRegex);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetPropertyFormModelName() const;
        TOptional<FString> GetDescription() const;
        TOptional<FString> GetMetadata() const;TSharedPtr<TArray<TSharedPtr<Model::FSlotModel>>> GetSlots() const;
        TOptional<FString> GetEnableUniquePropertyId() const;
        TOptional<FString> GetUniquePropertyIdRegex() const;

        static TSharedPtr<FUpdatePropertyFormModelMasterRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequestPtr;
}