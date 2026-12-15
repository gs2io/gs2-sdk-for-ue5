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
#include "Core/Domain/CacheDatabase.h"
#include "Core/Model/Gs2Error.h"
#include "Core/Model/ResultMetadata.h"

namespace Gs2::Core::Domain::Model
{
    typedef TFunction<void (FString, FString, FString)> FStampTaskEvent;
    typedef TFunction<void (FString, FString, FString)> FStampSheetEvent;
    typedef TFunction<void (Gs2::Core::Domain::FCacheDatabasePtr, FString, TOptional<int32>, FString, FString, FString)> FTransactionActionEvent;
    
    class GS2CORE_API FTransactionConfiguration
    {
    public:
        TOptional<FString> NamespaceName;
    
        FStampTaskEvent StampTaskEventHandler;
        FStampSheetEvent StampSheetEventHandler;
        FTransactionActionEvent VerifyActionEventHandler;
        FTransactionActionEvent ConsumeActionEventHandler;
        FTransactionActionEvent AcquireActionEventHandler;
    
        FTransactionConfiguration(
            TOptional<FString> NamespaceName,
            FStampTaskEvent StampTaskEventHandler,
            FStampSheetEvent StampSheetEventHandler
        );
        FTransactionConfiguration(
            TOptional<FString> NamespaceName,
            FTransactionActionEvent VerifyActionEventHandler,
            FTransactionActionEvent ConsumeActionEventHandler,
            FTransactionActionEvent AcquireActionEventHandler
        );
        FTransactionConfiguration(const FTransactionConfiguration& From);
        ~FTransactionConfiguration() = default;

        // Hands the handlers what the transactions issued by scripts (and by GS2-StateMachine)
        // during a call changed. They come back only in the metadata of the response.
        //
        // Returns the error of the first failed action. The server discards every write of
        // the call when one of them failed, so none is applied unless all succeeded. The model
        // the call returned has already been cached by then, and is left as it is.
        Gs2::Core::Model::FGs2ErrorPtr ApplyScriptTransactionResults(
            const Gs2::Core::Domain::FCacheDatabasePtr& Cache,
            const TSharedPtr<Gs2::Core::Model::FResultMetadata>& Metadata,
            const TOptional<int32> TimeOffset
        ) const;
    };
    typedef TSharedPtr<FTransactionConfiguration> FTransactionConfigurationPtr;
}
