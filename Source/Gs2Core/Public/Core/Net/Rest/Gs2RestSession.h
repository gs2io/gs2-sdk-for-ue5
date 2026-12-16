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
#include "Async/AsyncWork.h"
#include "../../Model/Region.h"
#include "../../Net/Gs2Session.h"
#include "Core/Net/Steady.h"
#include "Core/Net/Rest/RestSessionRequest.h"

namespace Gs2::Core::Net::Rest
{
    namespace Task
    {
        class GS2CORE_API FRestOpenTask;
        class GS2CORE_API FRestReOpenTask;
        class GS2CORE_API FRestCloseTask;
    }
    
    class GS2CORE_API FGs2RestSession final :
        public IGs2Session,
        public TSharedFromThis<FGs2RestSession>
    {
        Model::FGs2CredentialPtr CredentialValue;
        Model::ERegion RegionValue;
        FString OwnerIdValue;
        FString SteadyEndpointValue;
        mutable FCriticalSection DefaultContextStackLock;
        TOptional<FString> DefaultContextStackValue;

    public:
        explicit FGs2RestSession(
            const Model::FGs2CredentialPtr Credential
        );
        FGs2RestSession(
            const FGs2RestSession& From
        );
    
        FGs2RestSession(
            const Model::FGs2CredentialPtr Credential,
            const Model::ERegion Region
        );

        TSharedPtr<FAsyncTask<Task::FRestOpenTask>> Open();
        TSharedPtr<FAsyncTask<Task::FRestReOpenTask>> ReOpen();
        TSharedPtr<FAsyncTask<Task::FRestCloseTask>> Close();

        void SetSteadyEndpoint(const FString& SteadyEndpoint);
        FString SteadyEndpoint() const;
        bool HasSteadyEndpoint() const;

        // The context stack domain requests send when their FGs2 has no default context stack of its own.
        // The account authenticator runs GS2-Version's CheckVersion outside the domains (on every authentication)
        // and puts the version proof it returns here, so a project that enforces the version check on all APIs
        // lets the player through.
        void SetDefaultContextStack(const TOptional<FString>& ContextStack);
        TOptional<FString> DefaultContextStack() const;

        FString EndpointHost(const FString& Service) const;

        FRestSessionResponse Send(const FRestSessionRequest& Request) const;
        
        virtual FString OwnerId() const override;
        virtual void SetOwnerId(FString OwnerId);
        virtual Model::ERegion Region() const override;
        virtual FString RegionName() const override;
        // サーバーと同じく、GRN の {region} と {ownerId} を置き換える
        TOptional<FString> NormalizeGrn(const TOptional<FString>& Grn) const;
        virtual Model::FGs2CredentialPtr Credential() const override;
    };
	typedef TSharedPtr<FGs2RestSession, ESPMode::ThreadSafe> FGs2RestSessionPtr;
}
