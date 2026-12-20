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

#include "GlobalCounter/Domain/Model/Gs2GlobalCounterEzNamespaceDomain.h"

namespace Gs2::UE5::GlobalCounter::Domain::Model
{

    TOptional<FString> FEzNamespaceDomain::Status() const
    {
        return Domain->Status;
    }

    TOptional<FString> FEzNamespaceDomain::Url() const
    {
        return Domain->Url;
    }

    TOptional<FString> FEzNamespaceDomain::UploadToken() const
    {
        return Domain->UploadToken;
    }

    TOptional<FString> FEzNamespaceDomain::UploadUrl() const
    {
        return Domain->UploadUrl;
    }

    TOptional<FString> FEzNamespaceDomain::NextPageToken() const
    {
        return Domain->NextPageToken;
    }

    TOptional<FString> FEzNamespaceDomain::NamespaceName() const
    {
        return Domain->NamespaceName;
    }

    FEzNamespaceDomain::FEzNamespaceDomain(
        Gs2::GlobalCounter::Domain::Model::FNamespaceDomainPtr Domain,
        Gs2::UE5::Util::FGs2ConnectionPtr Connection
    ):
        Domain(Domain),
        ConnectionValue(Connection)
    {

    }

    FEzNamespaceDomain::FGetCountersTask::FGetCountersTask(
        TSharedPtr<FEzNamespaceDomain> Self,
        FString CounterName,
        TArray<FString> TargetIds,
        TOptional<int64> Season
    ): Self(Self), CounterName(CounterName), TargetIds(TargetIds), Season(Season)
    {

    }

    Gs2::Core::Model::FGs2ErrorPtr FEzNamespaceDomain::FGetCountersTask::Action(
        TSharedPtr<TSharedPtr<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterDomain>>>> Result
    )
    {
        const auto Future = Self->ConnectionValue->Run(
            [&]() -> Gs2::Core::Model::FGs2ErrorPtr {
                const auto Task = Self->Domain->GetCounters(
                    MakeShared<Gs2::GlobalCounter::Request::FGetCountersRequest>()
                        ->WithCounterName(CounterName)
                        ->WithTargetIds([&]{
                            auto Arr = MakeShared<TArray<FString>>();
                            for (auto Value : TargetIds) {
                                Arr->Add(Value);
                            }
                            return Arr;
                        }())
                        ->WithSeason(Season)
                );
                Task->StartSynchronousTask();
                if (Task->GetTask().IsError())
                {
                    Task->EnsureCompletion();
                    return Task->GetTask().Error();
                }
                *Result = MakeShared<TArray<TSharedPtr<Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterDomain>>>();
                for (auto Value : *Task->GetTask().Result()) {
                    (**Result).Add(MakeShared<Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterDomain>(
                        Value,
                        Self->ConnectionValue
                    ));
                }
                Task->EnsureCompletion();
                return nullptr;
            },
            nullptr
        );
        Future->StartSynchronousTask();
        if (Future->GetTask().IsError())
        {
            Future->EnsureCompletion();
            return Future->GetTask().Error();
        }
        Future->EnsureCompletion();
        return nullptr;
    }

    TSharedPtr<FAsyncTask<FEzNamespaceDomain::FGetCountersTask>> FEzNamespaceDomain::GetCounters(
        FString CounterName,
        TArray<FString> TargetIds,
        TOptional<int64> Season
    )
    {
        return Gs2::Core::Util::New<FAsyncTask<FGetCountersTask>>(
            this->AsShared(),
            CounterName,
            TargetIds,
            Season
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Iterator::FEzDescribeCounterModelsIteratorPtr FEzNamespaceDomain::CounterModels(
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Iterator::FEzDescribeCounterModelsIterator>(
            Domain,
            ConnectionValue
        );
    }

    Gs2::Core::Domain::CallbackID FEzNamespaceDomain::SubscribeCounterModels(TFunction<void()> Callback)
    {
        return Domain->SubscribeCounterModels(
            Callback
        );
    }

    void FEzNamespaceDomain::UnsubscribeCounterModels(
            Gs2::Core::Domain::CallbackID CallbackId)
    {
        Domain->UnsubscribeCounterModels(
            CallbackId
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterModelDomainPtr FEzNamespaceDomain::CounterModel(
        const FString CounterName
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterModelDomain>(
            Domain->CounterModel(
                CounterName
            ),
            ConnectionValue
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterDomainPtr FEzNamespaceDomain::Counter(
        const FString CounterName,
        const FString TargetId,
        const int64 Season
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Model::FEzCounterDomain>(
            Domain->Counter(
                CounterName,
                TargetId,
                Season
            ),
            ConnectionValue
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Model::FEzUserDomainPtr FEzNamespaceDomain::User(
        const FString UserId
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Model::FEzUserDomain>(
            Domain->User(
                UserId
            ),
            ConnectionValue
        );
    }

    Gs2::UE5::GlobalCounter::Domain::Model::FEzUserGameSessionDomainPtr FEzNamespaceDomain::Me(
        Gs2::UE5::Util::IGameSessionPtr GameSession
    ) const
    {
        return MakeShared<Gs2::UE5::GlobalCounter::Domain::Model::FEzUserGameSessionDomain>(
            Domain->AccessToken(
                GameSession->AccessToken()
            ),
            GameSession,
            ConnectionValue
        );
    }
}
