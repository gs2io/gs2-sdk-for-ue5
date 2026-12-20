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
#include "Core/Net/AbstractWebSocketGs2Client.h"
#include "Request/DescribeNamespacesRequest.h"
#include "Task/WebSocket/DescribeNamespacesTask.h"
#include "Request/CreateNamespaceRequest.h"
#include "Task/WebSocket/CreateNamespaceTask.h"
#include "Request/GetNamespaceStatusRequest.h"
#include "Task/WebSocket/GetNamespaceStatusTask.h"
#include "Request/GetNamespaceRequest.h"
#include "Task/WebSocket/GetNamespaceTask.h"
#include "Request/UpdateNamespaceRequest.h"
#include "Task/WebSocket/UpdateNamespaceTask.h"
#include "Request/DeleteNamespaceRequest.h"
#include "Task/WebSocket/DeleteNamespaceTask.h"
#include "Request/GetServiceVersionRequest.h"
#include "Task/WebSocket/GetServiceVersionTask.h"
#include "Request/DumpUserDataByUserIdRequest.h"
#include "Task/WebSocket/DumpUserDataByUserIdTask.h"
#include "Request/CheckDumpUserDataByUserIdRequest.h"
#include "Task/WebSocket/CheckDumpUserDataByUserIdTask.h"
#include "Request/CleanUserDataByUserIdRequest.h"
#include "Task/WebSocket/CleanUserDataByUserIdTask.h"
#include "Request/CheckCleanUserDataByUserIdRequest.h"
#include "Task/WebSocket/CheckCleanUserDataByUserIdTask.h"
#include "Request/PrepareImportUserDataByUserIdRequest.h"
#include "Task/WebSocket/PrepareImportUserDataByUserIdTask.h"
#include "Request/ImportUserDataByUserIdRequest.h"
#include "Task/WebSocket/ImportUserDataByUserIdTask.h"
#include "Request/CheckImportUserDataByUserIdRequest.h"
#include "Task/WebSocket/CheckImportUserDataByUserIdTask.h"
#include "Request/GetCounterRequest.h"
#include "Task/WebSocket/GetCounterTask.h"
#include "Request/GetCountersRequest.h"
#include "Task/WebSocket/GetCountersTask.h"
#include "Request/VerifyCounterValueByUserIdRequest.h"
#include "Task/WebSocket/VerifyCounterValueByUserIdTask.h"
#include "Request/VerifyCounterValueByStampTaskRequest.h"
#include "Task/WebSocket/VerifyCounterValueByStampTaskTask.h"
#include "Request/DescribeContributionsRequest.h"
#include "Task/WebSocket/DescribeContributionsTask.h"
#include "Request/DescribeContributionsByUserIdRequest.h"
#include "Task/WebSocket/DescribeContributionsByUserIdTask.h"
#include "Request/GetContributionRequest.h"
#include "Task/WebSocket/GetContributionTask.h"
#include "Request/GetContributionByUserIdRequest.h"
#include "Task/WebSocket/GetContributionByUserIdTask.h"
#include "Request/IncreaseByUserIdRequest.h"
#include "Task/WebSocket/IncreaseByUserIdTask.h"
#include "Request/CountUpByUserIdRequest.h"
#include "Task/WebSocket/CountUpByUserIdTask.h"
#include "Request/DecreaseByUserIdRequest.h"
#include "Task/WebSocket/DecreaseByUserIdTask.h"
#include "Request/VerifyContributionByUserIdRequest.h"
#include "Task/WebSocket/VerifyContributionByUserIdTask.h"
#include "Request/IncreaseByStampSheetRequest.h"
#include "Task/WebSocket/IncreaseByStampSheetTask.h"
#include "Request/CountUpByStampTaskRequest.h"
#include "Task/WebSocket/CountUpByStampTaskTask.h"
#include "Request/DecreaseByStampTaskRequest.h"
#include "Task/WebSocket/DecreaseByStampTaskTask.h"
#include "Request/VerifyContributionByStampTaskRequest.h"
#include "Task/WebSocket/VerifyContributionByStampTaskTask.h"
#include "Request/DescribeReceivedRewardsRequest.h"
#include "Task/WebSocket/DescribeReceivedRewardsTask.h"
#include "Request/DescribeReceivedRewardsByUserIdRequest.h"
#include "Task/WebSocket/DescribeReceivedRewardsByUserIdTask.h"
#include "Request/GetReceivedRewardRequest.h"
#include "Task/WebSocket/GetReceivedRewardTask.h"
#include "Request/GetReceivedRewardByUserIdRequest.h"
#include "Task/WebSocket/GetReceivedRewardByUserIdTask.h"
#include "Request/ReceiveRewardRequest.h"
#include "Task/WebSocket/ReceiveRewardTask.h"
#include "Request/ReceiveRewardByUserIdRequest.h"
#include "Task/WebSocket/ReceiveRewardByUserIdTask.h"
#include "Request/MarkReceivedByUserIdRequest.h"
#include "Task/WebSocket/MarkReceivedByUserIdTask.h"
#include "Request/MarkReceivedByStampTaskRequest.h"
#include "Task/WebSocket/MarkReceivedByStampTaskTask.h"
#include "Request/DescribeCounterModelMastersRequest.h"
#include "Task/WebSocket/DescribeCounterModelMastersTask.h"
#include "Request/CreateCounterModelMasterRequest.h"
#include "Task/WebSocket/CreateCounterModelMasterTask.h"
#include "Request/GetCounterModelMasterRequest.h"
#include "Task/WebSocket/GetCounterModelMasterTask.h"
#include "Request/UpdateCounterModelMasterRequest.h"
#include "Task/WebSocket/UpdateCounterModelMasterTask.h"
#include "Request/DeleteCounterModelMasterRequest.h"
#include "Task/WebSocket/DeleteCounterModelMasterTask.h"
#include "Request/ExportMasterRequest.h"
#include "Task/WebSocket/ExportMasterTask.h"
#include "Request/GetCurrentCounterMasterRequest.h"
#include "Task/WebSocket/GetCurrentCounterMasterTask.h"
#include "Request/PreUpdateCurrentCounterMasterRequest.h"
#include "Task/WebSocket/PreUpdateCurrentCounterMasterTask.h"
#include "Request/UpdateCurrentCounterMasterRequest.h"
#include "Task/WebSocket/UpdateCurrentCounterMasterTask.h"
#include "Request/UpdateCurrentCounterMasterFromGitHubRequest.h"
#include "Task/WebSocket/UpdateCurrentCounterMasterFromGitHubTask.h"
#include "Request/DescribeCounterModelsRequest.h"
#include "Task/WebSocket/DescribeCounterModelsTask.h"
#include "Request/GetCounterModelRequest.h"
#include "Task/WebSocket/GetCounterModelTask.h"

namespace Gs2::GlobalCounter
{
    class GS2GLOBALCOUNTER_API FGs2GlobalCounterWebSocketClient : Core::Net::FAbstractWebSocketGs2Client
    {
    public:
        explicit FGs2GlobalCounterWebSocketClient(
            const Core::Net::WebSocket::FGs2WebSocketSessionPtr Session
        ): FAbstractWebSocketGs2Client(Session)
        {
        }

        TSharedPtr<FAsyncTask<Task::WebSocket::FDescribeNamespacesTask>> DescribeNamespaces(
            const Request::FDescribeNamespacesRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FCreateNamespaceTask>> CreateNamespace(
            const Request::FCreateNamespaceRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetNamespaceStatusTask>> GetNamespaceStatus(
            const Request::FGetNamespaceStatusRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetNamespaceTask>> GetNamespace(
            const Request::FGetNamespaceRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FUpdateNamespaceTask>> UpdateNamespace(
            const Request::FUpdateNamespaceRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDeleteNamespaceTask>> DeleteNamespace(
            const Request::FDeleteNamespaceRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetServiceVersionTask>> GetServiceVersion(
            const Request::FGetServiceVersionRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDumpUserDataByUserIdTask>> DumpUserDataByUserId(
            const Request::FDumpUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FCheckDumpUserDataByUserIdTask>> CheckDumpUserDataByUserId(
            const Request::FCheckDumpUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FCleanUserDataByUserIdTask>> CleanUserDataByUserId(
            const Request::FCleanUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FCheckCleanUserDataByUserIdTask>> CheckCleanUserDataByUserId(
            const Request::FCheckCleanUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FPrepareImportUserDataByUserIdTask>> PrepareImportUserDataByUserId(
            const Request::FPrepareImportUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FImportUserDataByUserIdTask>> ImportUserDataByUserId(
            const Request::FImportUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FCheckImportUserDataByUserIdTask>> CheckImportUserDataByUserId(
            const Request::FCheckImportUserDataByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetCounterTask>> GetCounter(
            const Request::FGetCounterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetCountersTask>> GetCounters(
            const Request::FGetCountersRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FVerifyCounterValueByUserIdTask>> VerifyCounterValueByUserId(
            const Request::FVerifyCounterValueByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FVerifyCounterValueByStampTaskTask>> VerifyCounterValueByStampTask(
            const Request::FVerifyCounterValueByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDescribeContributionsTask>> DescribeContributions(
            const Request::FDescribeContributionsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDescribeContributionsByUserIdTask>> DescribeContributionsByUserId(
            const Request::FDescribeContributionsByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetContributionTask>> GetContribution(
            const Request::FGetContributionRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetContributionByUserIdTask>> GetContributionByUserId(
            const Request::FGetContributionByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FIncreaseByUserIdTask>> IncreaseByUserId(
            const Request::FIncreaseByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FCountUpByUserIdTask>> CountUpByUserId(
            const Request::FCountUpByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDecreaseByUserIdTask>> DecreaseByUserId(
            const Request::FDecreaseByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FVerifyContributionByUserIdTask>> VerifyContributionByUserId(
            const Request::FVerifyContributionByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FIncreaseByStampSheetTask>> IncreaseByStampSheet(
            const Request::FIncreaseByStampSheetRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FCountUpByStampTaskTask>> CountUpByStampTask(
            const Request::FCountUpByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDecreaseByStampTaskTask>> DecreaseByStampTask(
            const Request::FDecreaseByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FVerifyContributionByStampTaskTask>> VerifyContributionByStampTask(
            const Request::FVerifyContributionByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDescribeReceivedRewardsTask>> DescribeReceivedRewards(
            const Request::FDescribeReceivedRewardsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDescribeReceivedRewardsByUserIdTask>> DescribeReceivedRewardsByUserId(
            const Request::FDescribeReceivedRewardsByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetReceivedRewardTask>> GetReceivedReward(
            const Request::FGetReceivedRewardRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetReceivedRewardByUserIdTask>> GetReceivedRewardByUserId(
            const Request::FGetReceivedRewardByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FReceiveRewardTask>> ReceiveReward(
            const Request::FReceiveRewardRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FReceiveRewardByUserIdTask>> ReceiveRewardByUserId(
            const Request::FReceiveRewardByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FMarkReceivedByUserIdTask>> MarkReceivedByUserId(
            const Request::FMarkReceivedByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FMarkReceivedByStampTaskTask>> MarkReceivedByStampTask(
            const Request::FMarkReceivedByStampTaskRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDescribeCounterModelMastersTask>> DescribeCounterModelMasters(
            const Request::FDescribeCounterModelMastersRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FCreateCounterModelMasterTask>> CreateCounterModelMaster(
            const Request::FCreateCounterModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetCounterModelMasterTask>> GetCounterModelMaster(
            const Request::FGetCounterModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FUpdateCounterModelMasterTask>> UpdateCounterModelMaster(
            const Request::FUpdateCounterModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDeleteCounterModelMasterTask>> DeleteCounterModelMaster(
            const Request::FDeleteCounterModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FExportMasterTask>> ExportMaster(
            const Request::FExportMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetCurrentCounterMasterTask>> GetCurrentCounterMaster(
            const Request::FGetCurrentCounterMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FPreUpdateCurrentCounterMasterTask>> PreUpdateCurrentCounterMaster(
            const Request::FPreUpdateCurrentCounterMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FUpdateCurrentCounterMasterTask>> UpdateCurrentCounterMaster(
            const Request::FUpdateCurrentCounterMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FUpdateCurrentCounterMasterFromGitHubTask>> UpdateCurrentCounterMasterFromGitHub(
            const Request::FUpdateCurrentCounterMasterFromGitHubRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FDescribeCounterModelsTask>> DescribeCounterModels(
            const Request::FDescribeCounterModelsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::WebSocket::FGetCounterModelTask>> GetCounterModel(
            const Request::FGetCounterModelRequestPtr Request
        ) const;
    };
    typedef TSharedPtr<FGs2GlobalCounterWebSocketClient, ESPMode::ThreadSafe> FGs2GlobalCounterWebSocketClientPtr;
}