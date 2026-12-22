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

#include "SeasonRating/Model/ChangeRatingNotification.h"

namespace Gs2::SeasonRating::Model
{

    TSharedPtr<FChangeRatingNotification> FChangeRatingNotification::WithNamespaceName(
        const TOptional<FString> NamespaceName
    ) {
        NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }
    TOptional<FString> FChangeRatingNotification::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TSharedPtr<FChangeRatingNotification> FChangeRatingNotification::WithSeasonName(
        const TOptional<FString> SeasonName
    ) {
        SeasonNameValue = SeasonName;
        return SharedThis(this);
    }
    TOptional<FString> FChangeRatingNotification::GetSeasonName() const
    {
        return SeasonNameValue;
    }

    TSharedPtr<FChangeRatingNotification> FChangeRatingNotification::WithUserId(
        const TOptional<FString> UserId
    ) {
        UserIdValue = UserId;
        return SharedThis(this);
    }
    TOptional<FString> FChangeRatingNotification::GetUserId() const
    {
        return UserIdValue;
    }

    TSharedPtr<FChangeRatingNotification> FChangeRatingNotification::WithExperienceNamespaceName(
        const TOptional<FString> ExperienceNamespaceName
    ) {
        ExperienceNamespaceNameValue = ExperienceNamespaceName;
        return SharedThis(this);
    }
    TOptional<FString> FChangeRatingNotification::GetExperienceNamespaceName() const
    {
        return ExperienceNamespaceNameValue;
    }

    TSharedPtr<FChangeRatingNotification> FChangeRatingNotification::WithExperienceName(
        const TOptional<FString> ExperienceName
    ) {
        ExperienceNameValue = ExperienceName;
        return SharedThis(this);
    }
    TOptional<FString> FChangeRatingNotification::GetExperienceName() const
    {
        return ExperienceNameValue;
    }

    TSharedPtr<FChangeRatingNotification> FChangeRatingNotification::WithPropertyId(
        const TOptional<FString> PropertyId
    ) {
        PropertyIdValue = PropertyId;
        return SharedThis(this);
    }
    TOptional<FString> FChangeRatingNotification::GetPropertyId() const
    {
        return PropertyIdValue;
    }

    TSharedPtr<FChangeRatingNotification> FChangeRatingNotification::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FChangeRatingNotification>()
            ->WithNamespaceName(Data->HasField(ANSI_TO_TCHAR("namespaceName")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("namespaceName"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithSeasonName(Data->HasField(ANSI_TO_TCHAR("seasonName")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("seasonName"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithUserId(Data->HasField(ANSI_TO_TCHAR("userId")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("userId"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithExperienceNamespaceName(Data->HasField(ANSI_TO_TCHAR("experienceNamespaceName")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("experienceNamespaceName"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithExperienceName(Data->HasField(ANSI_TO_TCHAR("experienceName")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("experienceName"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithPropertyId(Data->HasField(ANSI_TO_TCHAR("propertyId")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("propertyId"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>());
    }
}
