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

// Model
#include "Model/Namespace.h"
#include "Model/Counter.h"
#include "Model/Contribution.h"
#include "Model/ReceivedReward.h"
#include "Model/CounterModelMaster.h"
#include "Model/CurrentCounterMaster.h"
#include "Model/GitHubCheckoutSetting.h"
#include "Model/LogSetting.h"
#include "Model/TransactionSetting.h"
#include "Model/TransactionSettingV2.h"
#include "Model/CounterModel.h"
#include "Model/CounterReward.h"
#include "Model/AcquireAction.h"
#include "Model/Config.h"
#include "Model/VerifyActionResult.h"
#include "Model/ConsumeActionResult.h"
#include "Model/AcquireActionResult.h"
#include "Model/TransactionResult.h"

// DescribeNamespaces
#include "Request/DescribeNamespacesRequest.h"
#include "Result/DescribeNamespacesResult.h"
#include "Task/Rest/DescribeNamespacesTask.h"
#include "Task/WebSocket/DescribeNamespacesTask.h"

// CreateNamespace
#include "Request/CreateNamespaceRequest.h"
#include "Result/CreateNamespaceResult.h"
#include "Task/Rest/CreateNamespaceTask.h"
#include "Task/WebSocket/CreateNamespaceTask.h"

// GetNamespaceStatus
#include "Request/GetNamespaceStatusRequest.h"
#include "Result/GetNamespaceStatusResult.h"
#include "Task/Rest/GetNamespaceStatusTask.h"
#include "Task/WebSocket/GetNamespaceStatusTask.h"

// GetNamespace
#include "Request/GetNamespaceRequest.h"
#include "Result/GetNamespaceResult.h"
#include "Task/Rest/GetNamespaceTask.h"
#include "Task/WebSocket/GetNamespaceTask.h"

// UpdateNamespace
#include "Request/UpdateNamespaceRequest.h"
#include "Result/UpdateNamespaceResult.h"
#include "Task/Rest/UpdateNamespaceTask.h"
#include "Task/WebSocket/UpdateNamespaceTask.h"

// DeleteNamespace
#include "Request/DeleteNamespaceRequest.h"
#include "Result/DeleteNamespaceResult.h"
#include "Task/Rest/DeleteNamespaceTask.h"
#include "Task/WebSocket/DeleteNamespaceTask.h"

// GetServiceVersion
#include "Request/GetServiceVersionRequest.h"
#include "Result/GetServiceVersionResult.h"
#include "Task/Rest/GetServiceVersionTask.h"
#include "Task/WebSocket/GetServiceVersionTask.h"

// DumpUserDataByUserId
#include "Request/DumpUserDataByUserIdRequest.h"
#include "Result/DumpUserDataByUserIdResult.h"
#include "Task/Rest/DumpUserDataByUserIdTask.h"
#include "Task/WebSocket/DumpUserDataByUserIdTask.h"

// CheckDumpUserDataByUserId
#include "Request/CheckDumpUserDataByUserIdRequest.h"
#include "Result/CheckDumpUserDataByUserIdResult.h"
#include "Task/Rest/CheckDumpUserDataByUserIdTask.h"
#include "Task/WebSocket/CheckDumpUserDataByUserIdTask.h"

// CleanUserDataByUserId
#include "Request/CleanUserDataByUserIdRequest.h"
#include "Result/CleanUserDataByUserIdResult.h"
#include "Task/Rest/CleanUserDataByUserIdTask.h"
#include "Task/WebSocket/CleanUserDataByUserIdTask.h"

// CheckCleanUserDataByUserId
#include "Request/CheckCleanUserDataByUserIdRequest.h"
#include "Result/CheckCleanUserDataByUserIdResult.h"
#include "Task/Rest/CheckCleanUserDataByUserIdTask.h"
#include "Task/WebSocket/CheckCleanUserDataByUserIdTask.h"

// PrepareImportUserDataByUserId
#include "Request/PrepareImportUserDataByUserIdRequest.h"
#include "Result/PrepareImportUserDataByUserIdResult.h"
#include "Task/Rest/PrepareImportUserDataByUserIdTask.h"
#include "Task/WebSocket/PrepareImportUserDataByUserIdTask.h"

// ImportUserDataByUserId
#include "Request/ImportUserDataByUserIdRequest.h"
#include "Result/ImportUserDataByUserIdResult.h"
#include "Task/Rest/ImportUserDataByUserIdTask.h"
#include "Task/WebSocket/ImportUserDataByUserIdTask.h"

// CheckImportUserDataByUserId
#include "Request/CheckImportUserDataByUserIdRequest.h"
#include "Result/CheckImportUserDataByUserIdResult.h"
#include "Task/Rest/CheckImportUserDataByUserIdTask.h"
#include "Task/WebSocket/CheckImportUserDataByUserIdTask.h"

// GetCounter
#include "Request/GetCounterRequest.h"
#include "Result/GetCounterResult.h"
#include "Task/Rest/GetCounterTask.h"
#include "Task/WebSocket/GetCounterTask.h"

// GetCounters
#include "Request/GetCountersRequest.h"
#include "Result/GetCountersResult.h"
#include "Task/Rest/GetCountersTask.h"
#include "Task/WebSocket/GetCountersTask.h"

// VerifyCounterValueByUserId
#include "Request/VerifyCounterValueByUserIdRequest.h"
#include "Result/VerifyCounterValueByUserIdResult.h"
#include "Task/Rest/VerifyCounterValueByUserIdTask.h"
#include "Task/WebSocket/VerifyCounterValueByUserIdTask.h"

// VerifyCounterValueByStampTask
#include "Request/VerifyCounterValueByStampTaskRequest.h"
#include "Result/VerifyCounterValueByStampTaskResult.h"
#include "Task/Rest/VerifyCounterValueByStampTaskTask.h"
#include "Task/WebSocket/VerifyCounterValueByStampTaskTask.h"

// DescribeContributions
#include "Request/DescribeContributionsRequest.h"
#include "Result/DescribeContributionsResult.h"
#include "Task/Rest/DescribeContributionsTask.h"
#include "Task/WebSocket/DescribeContributionsTask.h"

// DescribeContributionsByUserId
#include "Request/DescribeContributionsByUserIdRequest.h"
#include "Result/DescribeContributionsByUserIdResult.h"
#include "Task/Rest/DescribeContributionsByUserIdTask.h"
#include "Task/WebSocket/DescribeContributionsByUserIdTask.h"

// GetContribution
#include "Request/GetContributionRequest.h"
#include "Result/GetContributionResult.h"
#include "Task/Rest/GetContributionTask.h"
#include "Task/WebSocket/GetContributionTask.h"

// GetContributionByUserId
#include "Request/GetContributionByUserIdRequest.h"
#include "Result/GetContributionByUserIdResult.h"
#include "Task/Rest/GetContributionByUserIdTask.h"
#include "Task/WebSocket/GetContributionByUserIdTask.h"

// IncreaseByUserId
#include "Request/IncreaseByUserIdRequest.h"
#include "Result/IncreaseByUserIdResult.h"
#include "Task/Rest/IncreaseByUserIdTask.h"
#include "Task/WebSocket/IncreaseByUserIdTask.h"

// CountUpByUserId
#include "Request/CountUpByUserIdRequest.h"
#include "Result/CountUpByUserIdResult.h"
#include "Task/Rest/CountUpByUserIdTask.h"
#include "Task/WebSocket/CountUpByUserIdTask.h"

// DecreaseByUserId
#include "Request/DecreaseByUserIdRequest.h"
#include "Result/DecreaseByUserIdResult.h"
#include "Task/Rest/DecreaseByUserIdTask.h"
#include "Task/WebSocket/DecreaseByUserIdTask.h"

// VerifyContributionByUserId
#include "Request/VerifyContributionByUserIdRequest.h"
#include "Result/VerifyContributionByUserIdResult.h"
#include "Task/Rest/VerifyContributionByUserIdTask.h"
#include "Task/WebSocket/VerifyContributionByUserIdTask.h"

// IncreaseByStampSheet
#include "Request/IncreaseByStampSheetRequest.h"
#include "Result/IncreaseByStampSheetResult.h"
#include "Task/Rest/IncreaseByStampSheetTask.h"
#include "Task/WebSocket/IncreaseByStampSheetTask.h"

// CountUpByStampTask
#include "Request/CountUpByStampTaskRequest.h"
#include "Result/CountUpByStampTaskResult.h"
#include "Task/Rest/CountUpByStampTaskTask.h"
#include "Task/WebSocket/CountUpByStampTaskTask.h"

// DecreaseByStampTask
#include "Request/DecreaseByStampTaskRequest.h"
#include "Result/DecreaseByStampTaskResult.h"
#include "Task/Rest/DecreaseByStampTaskTask.h"
#include "Task/WebSocket/DecreaseByStampTaskTask.h"

// VerifyContributionByStampTask
#include "Request/VerifyContributionByStampTaskRequest.h"
#include "Result/VerifyContributionByStampTaskResult.h"
#include "Task/Rest/VerifyContributionByStampTaskTask.h"
#include "Task/WebSocket/VerifyContributionByStampTaskTask.h"

// DescribeReceivedRewards
#include "Request/DescribeReceivedRewardsRequest.h"
#include "Result/DescribeReceivedRewardsResult.h"
#include "Task/Rest/DescribeReceivedRewardsTask.h"
#include "Task/WebSocket/DescribeReceivedRewardsTask.h"

// DescribeReceivedRewardsByUserId
#include "Request/DescribeReceivedRewardsByUserIdRequest.h"
#include "Result/DescribeReceivedRewardsByUserIdResult.h"
#include "Task/Rest/DescribeReceivedRewardsByUserIdTask.h"
#include "Task/WebSocket/DescribeReceivedRewardsByUserIdTask.h"

// GetReceivedReward
#include "Request/GetReceivedRewardRequest.h"
#include "Result/GetReceivedRewardResult.h"
#include "Task/Rest/GetReceivedRewardTask.h"
#include "Task/WebSocket/GetReceivedRewardTask.h"

// GetReceivedRewardByUserId
#include "Request/GetReceivedRewardByUserIdRequest.h"
#include "Result/GetReceivedRewardByUserIdResult.h"
#include "Task/Rest/GetReceivedRewardByUserIdTask.h"
#include "Task/WebSocket/GetReceivedRewardByUserIdTask.h"

// ReceiveReward
#include "Request/ReceiveRewardRequest.h"
#include "Result/ReceiveRewardResult.h"
#include "Task/Rest/ReceiveRewardTask.h"
#include "Task/WebSocket/ReceiveRewardTask.h"

// ReceiveRewardByUserId
#include "Request/ReceiveRewardByUserIdRequest.h"
#include "Result/ReceiveRewardByUserIdResult.h"
#include "Task/Rest/ReceiveRewardByUserIdTask.h"
#include "Task/WebSocket/ReceiveRewardByUserIdTask.h"

// MarkReceivedByUserId
#include "Request/MarkReceivedByUserIdRequest.h"
#include "Result/MarkReceivedByUserIdResult.h"
#include "Task/Rest/MarkReceivedByUserIdTask.h"
#include "Task/WebSocket/MarkReceivedByUserIdTask.h"

// MarkReceivedByStampTask
#include "Request/MarkReceivedByStampTaskRequest.h"
#include "Result/MarkReceivedByStampTaskResult.h"
#include "Task/Rest/MarkReceivedByStampTaskTask.h"
#include "Task/WebSocket/MarkReceivedByStampTaskTask.h"

// DescribeCounterModelMasters
#include "Request/DescribeCounterModelMastersRequest.h"
#include "Result/DescribeCounterModelMastersResult.h"
#include "Task/Rest/DescribeCounterModelMastersTask.h"
#include "Task/WebSocket/DescribeCounterModelMastersTask.h"

// CreateCounterModelMaster
#include "Request/CreateCounterModelMasterRequest.h"
#include "Result/CreateCounterModelMasterResult.h"
#include "Task/Rest/CreateCounterModelMasterTask.h"
#include "Task/WebSocket/CreateCounterModelMasterTask.h"

// GetCounterModelMaster
#include "Request/GetCounterModelMasterRequest.h"
#include "Result/GetCounterModelMasterResult.h"
#include "Task/Rest/GetCounterModelMasterTask.h"
#include "Task/WebSocket/GetCounterModelMasterTask.h"

// UpdateCounterModelMaster
#include "Request/UpdateCounterModelMasterRequest.h"
#include "Result/UpdateCounterModelMasterResult.h"
#include "Task/Rest/UpdateCounterModelMasterTask.h"
#include "Task/WebSocket/UpdateCounterModelMasterTask.h"

// DeleteCounterModelMaster
#include "Request/DeleteCounterModelMasterRequest.h"
#include "Result/DeleteCounterModelMasterResult.h"
#include "Task/Rest/DeleteCounterModelMasterTask.h"
#include "Task/WebSocket/DeleteCounterModelMasterTask.h"

// ExportMaster
#include "Request/ExportMasterRequest.h"
#include "Result/ExportMasterResult.h"
#include "Task/Rest/ExportMasterTask.h"
#include "Task/WebSocket/ExportMasterTask.h"

// GetCurrentCounterMaster
#include "Request/GetCurrentCounterMasterRequest.h"
#include "Result/GetCurrentCounterMasterResult.h"
#include "Task/Rest/GetCurrentCounterMasterTask.h"
#include "Task/WebSocket/GetCurrentCounterMasterTask.h"

// PreUpdateCurrentCounterMaster
#include "Request/PreUpdateCurrentCounterMasterRequest.h"
#include "Result/PreUpdateCurrentCounterMasterResult.h"
#include "Task/Rest/PreUpdateCurrentCounterMasterTask.h"
#include "Task/WebSocket/PreUpdateCurrentCounterMasterTask.h"

// UpdateCurrentCounterMaster
#include "Request/UpdateCurrentCounterMasterRequest.h"
#include "Result/UpdateCurrentCounterMasterResult.h"
#include "Task/Rest/UpdateCurrentCounterMasterTask.h"
#include "Task/WebSocket/UpdateCurrentCounterMasterTask.h"

// UpdateCurrentCounterMasterFromGitHub
#include "Request/UpdateCurrentCounterMasterFromGitHubRequest.h"
#include "Result/UpdateCurrentCounterMasterFromGitHubResult.h"
#include "Task/Rest/UpdateCurrentCounterMasterFromGitHubTask.h"
#include "Task/WebSocket/UpdateCurrentCounterMasterFromGitHubTask.h"

// DescribeCounterModels
#include "Request/DescribeCounterModelsRequest.h"
#include "Result/DescribeCounterModelsResult.h"
#include "Task/Rest/DescribeCounterModelsTask.h"
#include "Task/WebSocket/DescribeCounterModelsTask.h"

// GetCounterModel
#include "Request/GetCounterModelRequest.h"
#include "Result/GetCounterModelResult.h"
#include "Task/Rest/GetCounterModelTask.h"
#include "Task/WebSocket/GetCounterModelTask.h"

// Client
#include "Gs2GlobalCounterRestClient.h"
#include "Gs2GlobalCounterWebSocketClient.h"