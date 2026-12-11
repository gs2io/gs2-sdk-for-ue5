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

namespace Gs2::Stamina::Request
{
    class FRecoverStaminaByRateByStampSheetRequest;

    class GS2STAMINA_API FRecoverStaminaByRateByStampSheetRequest final : public TSharedFromThis<FRecoverStaminaByRateByStampSheetRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> StampSheetValue;
        TOptional<FString> KeyIdValue;
        
    public:
        
        FRecoverStaminaByRateByStampSheetRequest();
        FRecoverStaminaByRateByStampSheetRequest(
            const FRecoverStaminaByRateByStampSheetRequest& From
        );
        ~FRecoverStaminaByRateByStampSheetRequest() = default;

        TSharedPtr<FRecoverStaminaByRateByStampSheetRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FRecoverStaminaByRateByStampSheetRequest> WithStampSheet(const TOptional<FString> StampSheet);
        TSharedPtr<FRecoverStaminaByRateByStampSheetRequest> WithKeyId(const TOptional<FString> KeyId);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetStampSheet() const;
        TOptional<FString> GetKeyId() const;

        static TSharedPtr<FRecoverStaminaByRateByStampSheetRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FRecoverStaminaByRateByStampSheetRequest> FRecoverStaminaByRateByStampSheetRequestPtr;
}