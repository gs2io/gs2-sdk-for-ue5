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
#include "../Model/Status.h"
#include "Gs2Experience/Public/Experience/Model/Status.h"

namespace Gs2::Grade::Result
{
    class GS2GRADE_API FSetGradeByUserIdResult final : public TSharedFromThis<FSetGradeByUserIdResult>
    {
        TSharedPtr<Model::FStatus> ItemValue;
        TSharedPtr<Model::FStatus> OldValue;
        TOptional<FString> ExperienceNamespaceNameValue;
        TSharedPtr<Gs2::Experience::Model::FStatus> ExperienceStatusValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FSetGradeByUserIdResult();
        FSetGradeByUserIdResult(
            const FSetGradeByUserIdResult& From
        );
        ~FSetGradeByUserIdResult() = default;

        TSharedPtr<FSetGradeByUserIdResult> WithItem(const TSharedPtr<Model::FStatus> Item);
        TSharedPtr<FSetGradeByUserIdResult> WithOld(const TSharedPtr<Model::FStatus> Old);
        TSharedPtr<FSetGradeByUserIdResult> WithExperienceNamespaceName(const TOptional<FString> ExperienceNamespaceName);
        TSharedPtr<FSetGradeByUserIdResult> WithExperienceStatus(const TSharedPtr<Gs2::Experience::Model::FStatus> ExperienceStatus);
        TSharedPtr<FSetGradeByUserIdResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<Model::FStatus> GetItem() const;
        TSharedPtr<Model::FStatus> GetOld() const;
        TOptional<FString> GetExperienceNamespaceName() const;
        TSharedPtr<Gs2::Experience::Model::FStatus> GetExperienceStatus() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FSetGradeByUserIdResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FSetGradeByUserIdResult, ESPMode::ThreadSafe> FSetGradeByUserIdResultPtr;
}