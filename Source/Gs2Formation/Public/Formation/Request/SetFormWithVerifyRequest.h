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
#include "../Model/Slot.h"

namespace Gs2::Formation::Request
{
    class FSetFormWithVerifyRequest;

    class GS2FORMATION_API FSetFormWithVerifyRequest final : public TSharedFromThis<FSetFormWithVerifyRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> AccessTokenValue;
        TOptional<FString> MoldModelNameValue;
        TOptional<int32> IndexValue;
        TSharedPtr<TArray<TSharedPtr<Model::FSlot>>> SlotsValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FSetFormWithVerifyRequest();
        FSetFormWithVerifyRequest(
            const FSetFormWithVerifyRequest& From
        );
        ~FSetFormWithVerifyRequest() = default;

        TSharedPtr<FSetFormWithVerifyRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FSetFormWithVerifyRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FSetFormWithVerifyRequest> WithAccessToken(const TOptional<FString> AccessToken);
        TSharedPtr<FSetFormWithVerifyRequest> WithMoldModelName(const TOptional<FString> MoldModelName);
        TSharedPtr<FSetFormWithVerifyRequest> WithIndex(const TOptional<int32> Index);
        TSharedPtr<FSetFormWithVerifyRequest> WithSlots(const TSharedPtr<TArray<TSharedPtr<Model::FSlot>>> Slots);
        TSharedPtr<FSetFormWithVerifyRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetAccessToken() const;
        TOptional<FString> GetMoldModelName() const;
        TOptional<int32> GetIndex() const;
        FString GetIndexString() const;TSharedPtr<TArray<TSharedPtr<Model::FSlot>>> GetSlots() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FSetFormWithVerifyRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSetFormWithVerifyRequest> FSetFormWithVerifyRequestPtr;
}