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
#include "Core/Net/AbstractGs2Client.h"
#include "Request/DescribeNamespacesRequest.h"
#include "Task/Rest/DescribeNamespacesTask.h"
#include "Request/CreateNamespaceRequest.h"
#include "Task/Rest/CreateNamespaceTask.h"
#include "Request/GetNamespaceStatusRequest.h"
#include "Task/Rest/GetNamespaceStatusTask.h"
#include "Request/GetNamespaceRequest.h"
#include "Task/Rest/GetNamespaceTask.h"
#include "Request/UpdateNamespaceRequest.h"
#include "Task/Rest/UpdateNamespaceTask.h"
#include "Request/DeleteNamespaceRequest.h"
#include "Task/Rest/DeleteNamespaceTask.h"
#include "Request/GetServiceVersionRequest.h"
#include "Task/Rest/GetServiceVersionTask.h"
#include "Request/DumpUserDataByUserIdRequest.h"
#include "Task/Rest/DumpUserDataByUserIdTask.h"
#include "Request/CheckDumpUserDataByUserIdRequest.h"
#include "Task/Rest/CheckDumpUserDataByUserIdTask.h"
#include "Request/CleanUserDataByUserIdRequest.h"
#include "Task/Rest/CleanUserDataByUserIdTask.h"
#include "Request/CheckCleanUserDataByUserIdRequest.h"
#include "Task/Rest/CheckCleanUserDataByUserIdTask.h"
#include "Request/PrepareImportUserDataByUserIdRequest.h"
#include "Task/Rest/PrepareImportUserDataByUserIdTask.h"
#include "Request/ImportUserDataByUserIdRequest.h"
#include "Task/Rest/ImportUserDataByUserIdTask.h"
#include "Request/CheckImportUserDataByUserIdRequest.h"
#include "Task/Rest/CheckImportUserDataByUserIdTask.h"
#include "Request/GetCounterRequest.h"
#include "Task/Rest/GetCounterTask.h"
#include "Request/GetCountersRequest.h"
#include "Task/Rest/GetCountersTask.h"
#include "Request/VerifyCounterValueByUserIdRequest.h"
#include "Task/Rest/VerifyCounterValueByUserIdTask.h"
#include "Request/VerifyCounterValueByStampTaskRequest.h"
#include "Task/Rest/VerifyCounterValueByStampTaskTask.h"
#include "Request/DescribeContributionsRequest.h"
#include "Task/Rest/DescribeContributionsTask.h"
#include "Request/DescribeContributionsByUserIdRequest.h"
#include "Task/Rest/DescribeContributionsByUserIdTask.h"
#include "Request/GetContributionRequest.h"
#include "Task/Rest/GetContributionTask.h"
#include "Request/GetContributionByUserIdRequest.h"
#include "Task/Rest/GetContributionByUserIdTask.h"
#include "Request/IncreaseByUserIdRequest.h"
#include "Task/Rest/IncreaseByUserIdTask.h"
#include "Request/CountUpByUserIdRequest.h"
#include "Task/Rest/CountUpByUserIdTask.h"
#include "Request/DecreaseByUserIdRequest.h"
#include "Task/Rest/DecreaseByUserIdTask.h"
#include "Request/VerifyContributionByUserIdRequest.h"
#include "Task/Rest/VerifyContributionByUserIdTask.h"
#include "Request/IncreaseByStampSheetRequest.h"
#include "Task/Rest/IncreaseByStampSheetTask.h"
#include "Request/CountUpByStampTaskRequest.h"
#include "Task/Rest/CountUpByStampTaskTask.h"
#include "Request/DecreaseByStampTaskRequest.h"
#include "Task/Rest/DecreaseByStampTaskTask.h"
#include "Request/VerifyContributionByStampTaskRequest.h"
#include "Task/Rest/VerifyContributionByStampTaskTask.h"
#include "Request/DescribeReceivedRewardsRequest.h"
#include "Task/Rest/DescribeReceivedRewardsTask.h"
#include "Request/DescribeReceivedRewardsByUserIdRequest.h"
#include "Task/Rest/DescribeReceivedRewardsByUserIdTask.h"
#include "Request/GetReceivedRewardRequest.h"
#include "Task/Rest/GetReceivedRewardTask.h"
#include "Request/GetReceivedRewardByUserIdRequest.h"
#include "Task/Rest/GetReceivedRewardByUserIdTask.h"
#include "Request/ReceiveRewardRequest.h"
#include "Task/Rest/ReceiveRewardTask.h"
#include "Request/ReceiveRewardByUserIdRequest.h"
#include "Task/Rest/ReceiveRewardByUserIdTask.h"
#include "Request/MarkReceivedByUserIdRequest.h"
#include "Task/Rest/MarkReceivedByUserIdTask.h"
#include "Request/MarkReceivedByStampTaskRequest.h"
#include "Task/Rest/MarkReceivedByStampTaskTask.h"
#include "Request/DescribeCounterModelMastersRequest.h"
#include "Task/Rest/DescribeCounterModelMastersTask.h"
#include "Request/CreateCounterModelMasterRequest.h"
#include "Task/Rest/CreateCounterModelMasterTask.h"
#include "Request/GetCounterModelMasterRequest.h"
#include "Task/Rest/GetCounterModelMasterTask.h"
#include "Request/UpdateCounterModelMasterRequest.h"
#include "Task/Rest/UpdateCounterModelMasterTask.h"
#include "Request/DeleteCounterModelMasterRequest.h"
#include "Task/Rest/DeleteCounterModelMasterTask.h"
#include "Request/ExportMasterRequest.h"
#include "Task/Rest/ExportMasterTask.h"
#include "Request/GetCurrentCounterMasterRequest.h"
#include "Task/Rest/GetCurrentCounterMasterTask.h"
#include "Request/PreUpdateCurrentCounterMasterRequest.h"
#include "Task/Rest/PreUpdateCurrentCounterMasterTask.h"
#include "Request/UpdateCurrentCounterMasterRequest.h"
#include "Task/Rest/UpdateCurrentCounterMasterTask.h"
#include "Request/UpdateCurrentCounterMasterFromGitHubRequest.h"
#include "Task/Rest/UpdateCurrentCounterMasterFromGitHubTask.h"
#include "Request/DescribeCounterModelsRequest.h"
#include "Task/Rest/DescribeCounterModelsTask.h"
#include "Request/GetCounterModelRequest.h"
#include "Task/Rest/GetCounterModelTask.h"

namespace Gs2::GlobalCounter
{
    class GS2GLOBALCOUNTER_API FGs2GlobalCounterRestClient : Core::Net::FAbstractGs2Client
    {
    public:
        explicit FGs2GlobalCounterRestClient(
            const Core::Net::Rest::FGs2RestSessionPtr Session
        ): FAbstractGs2Client(Session)
        {
        }

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeNamespacesTask>> DescribeNamespaces(
            const Request::FDescribeNamespacesRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreateNamespaceTask>> CreateNamespace(
            const Request::FCreateNamespaceRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetNamespaceStatusTask>> GetNamespaceStatus(
            const Request::FGetNamespaceStatusRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetNamespaceTask>> GetNamespace(
            const Request::FGetNamespaceRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateNamespaceTask>> UpdateNamespace(
            const Request::FUpdateNamespaceRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeleteNamespaceTask>> DeleteNamespace(
            const Request::FDeleteNamespaceRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetServiceVersionTask>> GetServiceVersion(
            const Request::FGetServiceVersionRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDumpUserDataByUserIdTask>> DumpUserDataByUserId(
            const Request::FDumpUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCheckDumpUserDataByUserIdTask>> CheckDumpUserDataByUserId(
            const Request::FCheckDumpUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCleanUserDataByUserIdTask>> CleanUserDataByUserId(
            const Request::FCleanUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCheckCleanUserDataByUserIdTask>> CheckCleanUserDataByUserId(
            const Request::FCheckCleanUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FPrepareImportUserDataByUserIdTask>> PrepareImportUserDataByUserId(
            const Request::FPrepareImportUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FImportUserDataByUserIdTask>> ImportUserDataByUserId(
            const Request::FImportUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCheckImportUserDataByUserIdTask>> CheckImportUserDataByUserId(
            const Request::FCheckImportUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetCounterTask>> GetCounter(
            const Request::FGetCounterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetCountersTask>> GetCounters(
            const Request::FGetCountersRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FVerifyCounterValueByUserIdTask>> VerifyCounterValueByUserId(
            const Request::FVerifyCounterValueByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FVerifyCounterValueByStampTaskTask>> VerifyCounterValueByStampTask(
            const Request::FVerifyCounterValueByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeContributionsTask>> DescribeContributions(
            const Request::FDescribeContributionsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeContributionsByUserIdTask>> DescribeContributionsByUserId(
            const Request::FDescribeContributionsByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetContributionTask>> GetContribution(
            const Request::FGetContributionRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetContributionByUserIdTask>> GetContributionByUserId(
            const Request::FGetContributionByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FIncreaseByUserIdTask>> IncreaseByUserId(
            const Request::FIncreaseByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCountUpByUserIdTask>> CountUpByUserId(
            const Request::FCountUpByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDecreaseByUserIdTask>> DecreaseByUserId(
            const Request::FDecreaseByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FVerifyContributionByUserIdTask>> VerifyContributionByUserId(
            const Request::FVerifyContributionByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FIncreaseByStampSheetTask>> IncreaseByStampSheet(
            const Request::FIncreaseByStampSheetRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCountUpByStampTaskTask>> CountUpByStampTask(
            const Request::FCountUpByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDecreaseByStampTaskTask>> DecreaseByStampTask(
            const Request::FDecreaseByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FVerifyContributionByStampTaskTask>> VerifyContributionByStampTask(
            const Request::FVerifyContributionByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeReceivedRewardsTask>> DescribeReceivedRewards(
            const Request::FDescribeReceivedRewardsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeReceivedRewardsByUserIdTask>> DescribeReceivedRewardsByUserId(
            const Request::FDescribeReceivedRewardsByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetReceivedRewardTask>> GetReceivedReward(
            const Request::FGetReceivedRewardRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetReceivedRewardByUserIdTask>> GetReceivedRewardByUserId(
            const Request::FGetReceivedRewardByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FReceiveRewardTask>> ReceiveReward(
            const Request::FReceiveRewardRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FReceiveRewardByUserIdTask>> ReceiveRewardByUserId(
            const Request::FReceiveRewardByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FMarkReceivedByUserIdTask>> MarkReceivedByUserId(
            const Request::FMarkReceivedByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FMarkReceivedByStampTaskTask>> MarkReceivedByStampTask(
            const Request::FMarkReceivedByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeCounterModelMastersTask>> DescribeCounterModelMasters(
            const Request::FDescribeCounterModelMastersRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreateCounterModelMasterTask>> CreateCounterModelMaster(
            const Request::FCreateCounterModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetCounterModelMasterTask>> GetCounterModelMaster(
            const Request::FGetCounterModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateCounterModelMasterTask>> UpdateCounterModelMaster(
            const Request::FUpdateCounterModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeleteCounterModelMasterTask>> DeleteCounterModelMaster(
            const Request::FDeleteCounterModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FExportMasterTask>> ExportMaster(
            const Request::FExportMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetCurrentCounterMasterTask>> GetCurrentCounterMaster(
            const Request::FGetCurrentCounterMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FPreUpdateCurrentCounterMasterTask>> PreUpdateCurrentCounterMaster(
            const Request::FPreUpdateCurrentCounterMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateCurrentCounterMasterTask>> UpdateCurrentCounterMaster(
            const Request::FUpdateCurrentCounterMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateCurrentCounterMasterFromGitHubTask>> UpdateCurrentCounterMasterFromGitHub(
            const Request::FUpdateCurrentCounterMasterFromGitHubRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeCounterModelsTask>> DescribeCounterModels(
            const Request::FDescribeCounterModelsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetCounterModelTask>> GetCounterModel(
            const Request::FGetCounterModelRequestPtr Request
        ) const;
    };
    typedef TSharedPtr<FGs2GlobalCounterRestClient, ESPMode::ThreadSafe> FGs2GlobalCounterRestClientPtr;
}