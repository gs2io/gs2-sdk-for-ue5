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

#include "Core/Model/Gs2Client.h"
#include "Gs2SeasonRating/Public/SeasonRating/Model/ChangeRatingNotification.h"
#include "Gs2SeasonRating.generated.h"

USTRUCT(BlueprintType)
struct FGs2SeasonRating
{
    GENERATED_BODY()

    Gs2::UE5::SeasonRating::Domain::FEzGs2SeasonRatingPtr Value = nullptr;
};

USTRUCT(BlueprintType)
struct FGs2SeasonRatingChangeRatingNotification
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString NamespaceName = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString SeasonName = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString UserId = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString ExperienceNamespaceName = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString ExperienceName = "";
    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FString PropertyId = "";
};

inline FGs2SeasonRatingChangeRatingNotification EzChangeRatingNotificationToFGs2SeasonRatingChangeRatingNotification(
    const Gs2::SeasonRating::Model::FChangeRatingNotificationPtr Model
)
{
    FGs2SeasonRatingChangeRatingNotification Value;
    Value.NamespaceName = Model->GetNamespaceName() ? *Model->GetNamespaceName() : "";
    Value.SeasonName = Model->GetSeasonName() ? *Model->GetSeasonName() : "";
    Value.UserId = Model->GetUserId() ? *Model->GetUserId() : "";
    Value.ExperienceNamespaceName = Model->GetExperienceNamespaceName() ? *Model->GetExperienceNamespaceName() : "";
    Value.ExperienceName = Model->GetExperienceName() ? *Model->GetExperienceName() : "";
    Value.PropertyId = Model->GetPropertyId() ? *Model->GetPropertyId() : "";
    return Value;
}

UDELEGATE(BlueprintAuthorityOnly)
DECLARE_DYNAMIC_DELEGATE_OneParam(FEzSeasonRatingChangeRatingNotificationEvent, FGs2SeasonRatingChangeRatingNotification, Notification);

USTRUCT(BlueprintType)
struct FBpSeasonRatingChangeRatingNotificationEvent
{
    GENERATED_BODY()

    UPROPERTY(Category = Gs2, BlueprintReadWrite)
    FEzSeasonRatingChangeRatingNotificationEvent Value;
};

UCLASS()
class BPGS2_API UGs2SeasonRatingFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, DisplayName="Gs2::SeasonRating::Service", Category="Game Server Services|GS2-SeasonRating", meta=(WorldContext="WorldContextObject"))
    static UPARAM(DisplayName="Service") FGs2SeasonRating Service(
        FGs2Client Client,
        FBpSeasonRatingChangeRatingNotificationEvent ChangeRatingNotification
    );

    UFUNCTION(BlueprintCallable, DisplayName="Gs2::SeasonRating::Namespace", Category="Game Server Services|GS2-SeasonRating|Namespace", meta=(WorldContext="WorldContextObject"))
    static UPARAM(DisplayName="Namespace") FGs2SeasonRatingNamespace Namespace(
        FGs2SeasonRating Service,
        FString NamespaceName
    );

};