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

// ReSharper disable CppUnusedIncludeDirective

#pragma once

#include "Core/Domain/Gs2Core.h"
#include "Auth/Gs2Auth.h"
#include "Log/Domain/Iterator/DescribeNamespacesIterator.h"
#include "Log/Domain/Iterator/QueryAccessLogIterator.h"
#include "Log/Domain/Iterator/CountAccessLogIterator.h"
#include "Log/Domain/Iterator/QueryIssueStampSheetLogIterator.h"
#include "Log/Domain/Iterator/CountIssueStampSheetLogIterator.h"
#include "Log/Domain/Iterator/QueryExecuteStampSheetLogIterator.h"
#include "Log/Domain/Iterator/CountExecuteStampSheetLogIterator.h"
#include "Log/Domain/Iterator/QueryExecuteStampTaskLogIterator.h"
#include "Log/Domain/Iterator/CountExecuteStampTaskLogIterator.h"
#include "Log/Domain/Iterator/QueryInGameLogIterator.h"
#include "Log/Domain/Iterator/QueryAccessLogWithTelemetryIterator.h"
#include "Log/Domain/Iterator/DescribeInsightsIterator.h"
#include "Log/Domain/Iterator/DescribeFacetModelsIterator.h"
#include "Log/Domain/Iterator/DescribeDashboardsIterator.h"
#include "Log/Domain/Iterator/QueryLogIterator.h"
#include "Log/Domain/Iterator/QueryTimeseriesIterator.h"
#include "Log/Domain/Iterator/DescribeMetricsIterator.h"
#include "Log/Domain/Iterator/DescribeLabelValuesIterator.h"

namespace Gs2::Core::Domain
{
    class FGs2;
    typedef TSharedPtr<FGs2> FGs2Ptr;
}

namespace Gs2::Log::Domain
{
    class FGs2LogDomain;
    typedef TSharedPtr<FGs2LogDomain> FGs2LogDomainPtr;
}

namespace Gs2::Log::Domain::Model
{
    class FNamespaceDomain;
    class FAccessLogDomain;
    class FIssueStampSheetLogDomain;
    class FExecuteStampSheetLogDomain;
    class FExecuteStampTaskLogDomain;
    class FInGameLogDomain;
    class FInGameLogAccessTokenDomain;
    class FAccessLogWithTelemetryDomain;
    class FUserDomain;
    class FUserAccessTokenDomain;
    class FInsightDomain;
    class FFacetModelDomain;
    class FDashboardDomain;
    class FLogEntryDomain;
    class FMetricModelDomain;

    class GS2LOG_API FMetricModelDomain:
        public TSharedFromThis<FMetricModelDomain>
    {
        const Core::Domain::FGs2Ptr Gs2;
        const Log::Domain::FGs2LogDomainPtr Service;
        const Gs2::Log::FGs2LogRestClientPtr Client;

        public:
        TSharedPtr<TArray<TSharedPtr<Gs2::Log::Model::FResourceFlowNode>>> Nodes;
        TSharedPtr<TArray<TSharedPtr<Gs2::Log::Model::FResourceFlowLink>>> Links;
        TSharedPtr<TArray<TSharedPtr<Gs2::Log::Model::FResourceFlowTrigger>>> Triggers;
        TOptional<double> Acquired;
        TOptional<double> Consumed;
        TOptional<int64> Units;
        TSharedPtr<TArray<TSharedPtr<Gs2::Log::Model::FResourceFlowNode>>> GetNodes() const
        {
            return Nodes;
        }
        TSharedPtr<TArray<TSharedPtr<Gs2::Log::Model::FResourceFlowLink>>> GetLinks() const
        {
            return Links;
        }
        TSharedPtr<TArray<TSharedPtr<Gs2::Log::Model::FResourceFlowTrigger>>> GetTriggers() const
        {
            return Triggers;
        }
        TOptional<double> GetAcquired() const
        {
            return Acquired;
        }
        TOptional<double> GetConsumed() const
        {
            return Consumed;
        }
        TOptional<int64> GetUnits() const
        {
            return Units;
        }
        TOptional<FString> NamespaceName;
        TOptional<FString> Name;
    private:

        FString ParentKey;

    public:

        FMetricModelDomain(
            const Core::Domain::FGs2Ptr& Gs2,
            const Log::Domain::FGs2LogDomainPtr& Service,
            const TOptional<FString> NamespaceName,
            const TOptional<FString> Name
            // ReSharper disable once CppMemberInitializersOrder
        );

        FMetricModelDomain(
            const FMetricModelDomain& From
        );

        static FString CreateCacheParentKey(
            TOptional<FString> NamespaceName,
            TOptional<FString> Name,
            FString ChildType
        );

        static FString CreateCacheKey(
            TOptional<FString> Name
        );

        class GS2LOG_API FModelTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Log::Model::FMetricModel>,
            public TSharedFromThis<FModelTask>
        {
            const TSharedPtr<FMetricModelDomain> Self;
        public:
            explicit FModelTask(
                const TSharedPtr<FMetricModelDomain> Self
            );

            FModelTask(
                const FModelTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Log::Model::FMetricModel>> Result
            ) override;
        };
        friend FModelTask;

        TSharedPtr<FAsyncTask<FModelTask>> Model();

        void Invalidate();

        Gs2::Core::Domain::CallbackID Subscribe(
            TFunction<void(Gs2::Log::Model::FMetricModelPtr)> Callback
        );

        class GS2LOG_API FSubscribeWithInitialCallTask final :
            public Gs2::Core::Util::TGs2Future<Gs2::Core::Domain::CallbackID>,
            public TSharedFromThis<FSubscribeWithInitialCallTask>
        {
            const TSharedPtr<FMetricModelDomain> Self;
            const TFunction<void(Gs2::Log::Model::FMetricModelPtr)> Callback;
        public:
            FSubscribeWithInitialCallTask(
                const TSharedPtr<FMetricModelDomain>& Self,
                TFunction<void(Gs2::Log::Model::FMetricModelPtr)> Callback
            );

            FSubscribeWithInitialCallTask(
                const FSubscribeWithInitialCallTask& From
            );

            virtual Gs2::Core::Model::FGs2ErrorPtr Action(
                TSharedPtr<TSharedPtr<Gs2::Core::Domain::CallbackID>> Result
            ) override;
        };

        TSharedPtr<FAsyncTask<FSubscribeWithInitialCallTask>> SubscribeWithInitialCall(
            TFunction<void(Gs2::Log::Model::FMetricModelPtr)> Callback
        );

        void Unsubscribe(
            Gs2::Core::Domain::CallbackID CallbackID
        );

    };

    typedef TSharedPtr<FMetricModelDomain> FMetricModelDomainPtr;
}
