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
#include "../Model/Job.h"

namespace Gs2::JobQueue::Request
{
    class FRestoreJobByUserIdRequest;

    class GS2JOBQUEUE_API FRestoreJobByUserIdRequest final : public TSharedFromThis<FRestoreJobByUserIdRequest>
    {
        TOptional<FString> ContextStackValue;
        TOptional<FString> NamespaceNameValue;
        TOptional<FString> UserIdValue;
        TSharedPtr<Model::FJob> JobValue;
        TOptional<FString> TimeOffsetTokenValue;
        TOptional<FString> DuplicationAvoiderValue;
        
    public:
        
        FRestoreJobByUserIdRequest();
        FRestoreJobByUserIdRequest(
            const FRestoreJobByUserIdRequest& From
        );
        ~FRestoreJobByUserIdRequest() = default;

        TSharedPtr<FRestoreJobByUserIdRequest> WithContextStack(const TOptional<FString> ContextStack);
        TSharedPtr<FRestoreJobByUserIdRequest> WithNamespaceName(const TOptional<FString> NamespaceName);
        TSharedPtr<FRestoreJobByUserIdRequest> WithUserId(const TOptional<FString> UserId);
        TSharedPtr<FRestoreJobByUserIdRequest> WithJob(const TSharedPtr<Model::FJob> Job);
        TSharedPtr<FRestoreJobByUserIdRequest> WithTimeOffsetToken(const TOptional<FString> TimeOffsetToken);
        TSharedPtr<FRestoreJobByUserIdRequest> WithDuplicationAvoider(const TOptional<FString> DuplicationAvoider);

        TOptional<FString> GetContextStack() const;
        TOptional<FString> GetNamespaceName() const;
        TOptional<FString> GetUserId() const;
        TSharedPtr<Model::FJob> GetJob() const;
        TOptional<FString> GetTimeOffsetToken() const;
        TOptional<FString> GetDuplicationAvoider() const;

        static TSharedPtr<FRestoreJobByUserIdRequest> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FRestoreJobByUserIdRequest> FRestoreJobByUserIdRequestPtr;
}