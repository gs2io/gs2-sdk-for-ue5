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
 *
 * deny overwrite
 */

#if defined(_MSC_VER)
#pragma warning (push)
#pragma warning (disable: 4458) // Declaration hides class member
#elif defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wshadow" // declaration shadows a field of
#endif

#include "Version/Domain/Model/CheckerAccessToken.h"
#include "Version/Domain/Model/Checker.h"
#include "Version/Domain/Model/Namespace.h"
#include "Version/Domain/Model/VersionModelMaster.h"
#include "Version/Domain/Model/VersionModel.h"
#include "Version/Domain/Model/MaintenanceModelMaster.h"
#include "Version/Domain/Model/MaintenanceModel.h"
#include "Version/Domain/Model/AcceptVersion.h"
#include "Version/Domain/Model/AcceptVersionAccessToken.h"
#include "Version/Domain/Model/Checker.h"
#include "Version/Domain/Model/CheckerAccessToken.h"
#include "Version/Domain/Model/User.h"
#include "Version/Domain/Model/UserAccessToken.h"
#include "Version/Domain/Model/CurrentVersionMaster.h"

#include "Core/Domain/Gs2.h"
#include "Core/Domain/Transaction/JobQueueJobDomainFactory.h"
#include "Core/Domain/Transaction/InternalTransactionDomainFactory.h"
#include "Core/Domain/Transaction/ManualTransactionAccessTokenDomain.h"

namespace Gs2::Version::Domain::Model
{

    FCheckerAccessTokenDomain::FCheckerAccessTokenDomain(
        const Core::Domain::FGs2Ptr& Gs2,
        const Version::Domain::FGs2VersionDomainPtr& Service,
        const TOptional<FString> NamespaceName,
        const Gs2::Auth::Model::FAccessTokenPtr& AccessToken
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Service(Service),
        Client(MakeShared<Gs2::Version::FGs2VersionRestClient>(Gs2->RestSession)),
        NamespaceName(NamespaceName),
        AccessToken(AccessToken),
        ParentKey(Gs2::Version::Domain::Model::FUserDomain::CreateCacheParentKey(
            NamespaceName,
            UserId(),
            "Checker"
        ))
    {
    }

    FCheckerAccessTokenDomain::FCheckerAccessTokenDomain(
        const FCheckerAccessTokenDomain& From
    ):
        Gs2(From.Gs2),
        Service(From.Service),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        AccessToken(From.AccessToken),
        ParentKey(From.ParentKey)
    {

    }

    FCheckerAccessTokenDomain::FCheckVersionTask::FCheckVersionTask(
        const TSharedPtr<FCheckerAccessTokenDomain>& Self,
        const Request::FCheckVersionRequestPtr Request
    ): Self(Self), Request(Request)
    {

    }

    FCheckerAccessTokenDomain::FCheckVersionTask::FCheckVersionTask(
        const FCheckVersionTask& From
    ): TGs2Future(From), Self(From.Self), Request(From.Request)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FCheckerAccessTokenDomain::FCheckVersionTask::Action(
        TSharedPtr<TSharedPtr<Gs2::Version::Domain::Model::FCheckerAccessTokenDomain>> Result
    )
    {
        Request
            ->WithContextStack((!Request->GetContextStack().IsSet() || Request->GetContextStack()->IsEmpty()) ? Self->Gs2->DefaultContextStack : Request->GetContextStack())
            ->WithNamespaceName(Self->NamespaceName)
            ->WithAccessToken(Self->AccessToken->GetToken());
        const auto Future = Self->Client->CheckVersion(
            Request
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            return Future->GetTask().Error();
        }
        const auto ResultModel = Future->GetTask().Result();
        Future->EnsureCompletion();

        if (const auto ScriptTransactionError = Self->Gs2->UpdateCacheFromScriptTransactionResults(
            ResultModel.IsValid() ? ResultModel->GetMetadata() : nullptr,
            Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>()
        ); ScriptTransactionError.IsValid())
        {
            return ScriptTransactionError;
        }
        const auto Domain = Self;
        if (ResultModel != nullptr)
        {
            if (ResultModel->GetProjectToken().IsSet())
            {
                Self->ProjectToken = Domain->ProjectToken = ResultModel->GetProjectToken();
            }
            Self->Warnings = Domain->Warnings = ResultModel->GetWarnings();
            Self->Errors = Domain->Errors = ResultModel->GetErrors();
            Self->Maintenances = Domain->Maintenances = ResultModel->GetMaintenances();
/* diff +++ start */
            // When the namespace enforces the version check on all APIs, the result carries the proof in its
            // context stack. Make it the default so every later request carries it.
            if (ResultModel->GetNewContextStack().IsSet() && !ResultModel->GetNewContextStack()->IsEmpty())
            {
                Self->Gs2->DefaultContextStack = ResultModel->GetNewContextStack();
            }
/* diff +++ end */
        }
        *Result = Domain;
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FCheckerAccessTokenDomain::FCheckVersionTask>> FCheckerAccessTokenDomain::CheckVersion(
        Request::FCheckVersionRequestPtr Request
    ) {
        return Gs2::Core::Util::New<FAsyncTask<FCheckVersionTask>>(this->AsShared(), Request);
    }

    FString FCheckerAccessTokenDomain::CreateCacheParentKey(
        TOptional<FString> NamespaceName,
        TOptional<FString> UserId,
        FString ChildType
    )
    {
        return FString("") +
            (NamespaceName.IsSet() ? *NamespaceName : "null") + ":" +
            (UserId.IsSet() ? *UserId : "null") + ":" +
            ChildType;
    }

    FString FCheckerAccessTokenDomain::CreateCacheKey(
    )
    {
        return "Singleton";
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif
