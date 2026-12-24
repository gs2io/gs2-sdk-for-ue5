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
#include "Request/DescribeAccountsRequest.h"
#include "Task/Rest/DescribeAccountsTask.h"
#include "Request/CreateAccountRequest.h"
#include "Task/Rest/CreateAccountTask.h"
#include "Request/UpdateTimeOffsetRequest.h"
#include "Task/Rest/UpdateTimeOffsetTask.h"
#include "Request/UpdateBannedRequest.h"
#include "Task/Rest/UpdateBannedTask.h"
#include "Request/AddBanRequest.h"
#include "Task/Rest/AddBanTask.h"
#include "Request/RemoveBanRequest.h"
#include "Task/Rest/RemoveBanTask.h"
#include "Request/GetAccountRequest.h"
#include "Task/Rest/GetAccountTask.h"
#include "Request/DeleteAccountRequest.h"
#include "Task/Rest/DeleteAccountTask.h"
#include "Request/AuthenticationRequest.h"
#include "Task/Rest/AuthenticationTask.h"
#include "Request/PreviewTakeOverRequest.h"
#include "Task/Rest/PreviewTakeOverTask.h"
#include "Request/PreviewTakeOverOpenIdConnectRequest.h"
#include "Task/Rest/PreviewTakeOverOpenIdConnectTask.h"
#include "Request/RequestDeletionRequest.h"
#include "Task/Rest/RequestDeletionTask.h"
#include "Request/RequestDeletionByUserIdRequest.h"
#include "Task/Rest/RequestDeletionByUserIdTask.h"
#include "Request/CancelDeletionRequest.h"
#include "Task/Rest/CancelDeletionTask.h"
#include "Request/CancelDeletionByUserIdRequest.h"
#include "Task/Rest/CancelDeletionByUserIdTask.h"
#include "Request/ExecuteDeletionRequest.h"
#include "Task/Rest/ExecuteDeletionTask.h"
#include "Request/ExecuteDeletionByUserIdRequest.h"
#include "Task/Rest/ExecuteDeletionByUserIdTask.h"
#include "Request/DescribeTakeOversRequest.h"
#include "Task/Rest/DescribeTakeOversTask.h"
#include "Request/DescribeTakeOversByUserIdRequest.h"
#include "Task/Rest/DescribeTakeOversByUserIdTask.h"
#include "Request/CreateTakeOverRequest.h"
#include "Task/Rest/CreateTakeOverTask.h"
#include "Request/CreateTakeOverByUserIdRequest.h"
#include "Task/Rest/CreateTakeOverByUserIdTask.h"
#include "Request/IssueTakeOverCodeRequest.h"
#include "Task/Rest/IssueTakeOverCodeTask.h"
#include "Request/IssueTakeOverCodeByUserIdRequest.h"
#include "Task/Rest/IssueTakeOverCodeByUserIdTask.h"
#include "Request/CreateTakeOverOpenIdConnectRequest.h"
#include "Task/Rest/CreateTakeOverOpenIdConnectTask.h"
#include "Request/CreateTakeOverOpenIdConnectAndByUserIdRequest.h"
#include "Task/Rest/CreateTakeOverOpenIdConnectAndByUserIdTask.h"
#include "Request/GetTakeOverRequest.h"
#include "Task/Rest/GetTakeOverTask.h"
#include "Request/GetTakeOverByUserIdRequest.h"
#include "Task/Rest/GetTakeOverByUserIdTask.h"
#include "Request/UpdateTakeOverRequest.h"
#include "Task/Rest/UpdateTakeOverTask.h"
#include "Request/UpdateTakeOverByUserIdRequest.h"
#include "Task/Rest/UpdateTakeOverByUserIdTask.h"
#include "Request/UpdateTakeOverOpenIdConnectRequest.h"
#include "Task/Rest/UpdateTakeOverOpenIdConnectTask.h"
#include "Request/UpdateTakeOverOpenIdConnectByUserIdRequest.h"
#include "Task/Rest/UpdateTakeOverOpenIdConnectByUserIdTask.h"
#include "Request/DeleteTakeOverRequest.h"
#include "Task/Rest/DeleteTakeOverTask.h"
#include "Request/DeleteTakeOverByUserIdentifierRequest.h"
#include "Task/Rest/DeleteTakeOverByUserIdentifierTask.h"
#include "Request/DeleteTakeOverByUserIdRequest.h"
#include "Task/Rest/DeleteTakeOverByUserIdTask.h"
#include "Request/DoTakeOverRequest.h"
#include "Task/Rest/DoTakeOverTask.h"
#include "Request/DoTakeOverOpenIdConnectRequest.h"
#include "Task/Rest/DoTakeOverOpenIdConnectTask.h"
#include "Request/GetAuthorizationUrlRequest.h"
#include "Task/Rest/GetAuthorizationUrlTask.h"
#include "Request/DescribePlatformIdsRequest.h"
#include "Task/Rest/DescribePlatformIdsTask.h"
#include "Request/DescribePlatformIdsByUserIdRequest.h"
#include "Task/Rest/DescribePlatformIdsByUserIdTask.h"
#include "Request/CreatePlatformIdRequest.h"
#include "Task/Rest/CreatePlatformIdTask.h"
#include "Request/CreatePlatformIdByUserIdRequest.h"
#include "Task/Rest/CreatePlatformIdByUserIdTask.h"
#include "Request/GetPlatformIdRequest.h"
#include "Task/Rest/GetPlatformIdTask.h"
#include "Request/GetPlatformIdByUserIdRequest.h"
#include "Task/Rest/GetPlatformIdByUserIdTask.h"
#include "Request/FindPlatformIdRequest.h"
#include "Task/Rest/FindPlatformIdTask.h"
#include "Request/FindPlatformIdByUserIdRequest.h"
#include "Task/Rest/FindPlatformIdByUserIdTask.h"
#include "Request/DeletePlatformIdRequest.h"
#include "Task/Rest/DeletePlatformIdTask.h"
#include "Request/DeletePlatformIdByUserIdentifierRequest.h"
#include "Task/Rest/DeletePlatformIdByUserIdentifierTask.h"
#include "Request/DeletePlatformIdByUserIdRequest.h"
#include "Task/Rest/DeletePlatformIdByUserIdTask.h"
#include "Request/GetDataOwnerByUserIdRequest.h"
#include "Task/Rest/GetDataOwnerByUserIdTask.h"
#include "Request/UpdateDataOwnerByUserIdRequest.h"
#include "Task/Rest/UpdateDataOwnerByUserIdTask.h"
#include "Request/DeleteDataOwnerByUserIdRequest.h"
#include "Task/Rest/DeleteDataOwnerByUserIdTask.h"
#include "Request/DescribeRevocationResultsRequest.h"
#include "Task/Rest/DescribeRevocationResultsTask.h"
#include "Request/DescribeRevocationResultsByUserIdRequest.h"
#include "Task/Rest/DescribeRevocationResultsByUserIdTask.h"
#include "Request/GetRevocationResultRequest.h"
#include "Task/Rest/GetRevocationResultTask.h"
#include "Request/DescribeTakeOverTypeModelsRequest.h"
#include "Task/Rest/DescribeTakeOverTypeModelsTask.h"
#include "Request/GetTakeOverTypeModelRequest.h"
#include "Task/Rest/GetTakeOverTypeModelTask.h"
#include "Request/DescribeTakeOverTypeModelMastersRequest.h"
#include "Task/Rest/DescribeTakeOverTypeModelMastersTask.h"
#include "Request/CreateTakeOverTypeModelMasterRequest.h"
#include "Task/Rest/CreateTakeOverTypeModelMasterTask.h"
#include "Request/GetTakeOverTypeModelMasterRequest.h"
#include "Task/Rest/GetTakeOverTypeModelMasterTask.h"
#include "Request/UpdateTakeOverTypeModelMasterRequest.h"
#include "Task/Rest/UpdateTakeOverTypeModelMasterTask.h"
#include "Request/DeleteTakeOverTypeModelMasterRequest.h"
#include "Task/Rest/DeleteTakeOverTypeModelMasterTask.h"
#include "Request/ExportMasterRequest.h"
#include "Task/Rest/ExportMasterTask.h"
#include "Request/GetCurrentModelMasterRequest.h"
#include "Task/Rest/GetCurrentModelMasterTask.h"
#include "Request/PreUpdateCurrentModelMasterRequest.h"
#include "Task/Rest/PreUpdateCurrentModelMasterTask.h"
#include "Request/UpdateCurrentModelMasterRequest.h"
#include "Task/Rest/UpdateCurrentModelMasterTask.h"
#include "Request/UpdateCurrentModelMasterFromGitHubRequest.h"
#include "Task/Rest/UpdateCurrentModelMasterFromGitHubTask.h"

namespace Gs2::Account
{
    class GS2ACCOUNT_API FGs2AccountRestClient : Core::Net::FAbstractGs2Client
    {
    public:
        explicit FGs2AccountRestClient(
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

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeAccountsTask>> DescribeAccounts(
            const Request::FDescribeAccountsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreateAccountTask>> CreateAccount(
            const Request::FCreateAccountRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateTimeOffsetTask>> UpdateTimeOffset(
            const Request::FUpdateTimeOffsetRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateBannedTask>> UpdateBanned(
            const Request::FUpdateBannedRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FAddBanTask>> AddBan(
            const Request::FAddBanRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FRemoveBanTask>> RemoveBan(
            const Request::FRemoveBanRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetAccountTask>> GetAccount(
            const Request::FGetAccountRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeleteAccountTask>> DeleteAccount(
            const Request::FDeleteAccountRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FAuthenticationTask>> Authentication(
            const Request::FAuthenticationRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FPreviewTakeOverTask>> PreviewTakeOver(
            const Request::FPreviewTakeOverRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FPreviewTakeOverOpenIdConnectTask>> PreviewTakeOverOpenIdConnect(
            const Request::FPreviewTakeOverOpenIdConnectRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FRequestDeletionTask>> RequestDeletion(
            const Request::FRequestDeletionRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FRequestDeletionByUserIdTask>> RequestDeletionByUserId(
            const Request::FRequestDeletionByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCancelDeletionTask>> CancelDeletion(
            const Request::FCancelDeletionRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCancelDeletionByUserIdTask>> CancelDeletionByUserId(
            const Request::FCancelDeletionByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FExecuteDeletionTask>> ExecuteDeletion(
            const Request::FExecuteDeletionRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FExecuteDeletionByUserIdTask>> ExecuteDeletionByUserId(
            const Request::FExecuteDeletionByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeTakeOversTask>> DescribeTakeOvers(
            const Request::FDescribeTakeOversRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeTakeOversByUserIdTask>> DescribeTakeOversByUserId(
            const Request::FDescribeTakeOversByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreateTakeOverTask>> CreateTakeOver(
            const Request::FCreateTakeOverRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreateTakeOverByUserIdTask>> CreateTakeOverByUserId(
            const Request::FCreateTakeOverByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FIssueTakeOverCodeTask>> IssueTakeOverCode(
            const Request::FIssueTakeOverCodeRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FIssueTakeOverCodeByUserIdTask>> IssueTakeOverCodeByUserId(
            const Request::FIssueTakeOverCodeByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreateTakeOverOpenIdConnectTask>> CreateTakeOverOpenIdConnect(
            const Request::FCreateTakeOverOpenIdConnectRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreateTakeOverOpenIdConnectAndByUserIdTask>> CreateTakeOverOpenIdConnectAndByUserId(
            const Request::FCreateTakeOverOpenIdConnectAndByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetTakeOverTask>> GetTakeOver(
            const Request::FGetTakeOverRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetTakeOverByUserIdTask>> GetTakeOverByUserId(
            const Request::FGetTakeOverByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateTakeOverTask>> UpdateTakeOver(
            const Request::FUpdateTakeOverRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateTakeOverByUserIdTask>> UpdateTakeOverByUserId(
            const Request::FUpdateTakeOverByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateTakeOverOpenIdConnectTask>> UpdateTakeOverOpenIdConnect(
            const Request::FUpdateTakeOverOpenIdConnectRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateTakeOverOpenIdConnectByUserIdTask>> UpdateTakeOverOpenIdConnectByUserId(
            const Request::FUpdateTakeOverOpenIdConnectByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeleteTakeOverTask>> DeleteTakeOver(
            const Request::FDeleteTakeOverRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeleteTakeOverByUserIdentifierTask>> DeleteTakeOverByUserIdentifier(
            const Request::FDeleteTakeOverByUserIdentifierRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeleteTakeOverByUserIdTask>> DeleteTakeOverByUserId(
            const Request::FDeleteTakeOverByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDoTakeOverTask>> DoTakeOver(
            const Request::FDoTakeOverRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDoTakeOverOpenIdConnectTask>> DoTakeOverOpenIdConnect(
            const Request::FDoTakeOverOpenIdConnectRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetAuthorizationUrlTask>> GetAuthorizationUrl(
            const Request::FGetAuthorizationUrlRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribePlatformIdsTask>> DescribePlatformIds(
            const Request::FDescribePlatformIdsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribePlatformIdsByUserIdTask>> DescribePlatformIdsByUserId(
            const Request::FDescribePlatformIdsByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreatePlatformIdTask>> CreatePlatformId(
            const Request::FCreatePlatformIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreatePlatformIdByUserIdTask>> CreatePlatformIdByUserId(
            const Request::FCreatePlatformIdByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetPlatformIdTask>> GetPlatformId(
            const Request::FGetPlatformIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetPlatformIdByUserIdTask>> GetPlatformIdByUserId(
            const Request::FGetPlatformIdByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FFindPlatformIdTask>> FindPlatformId(
            const Request::FFindPlatformIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FFindPlatformIdByUserIdTask>> FindPlatformIdByUserId(
            const Request::FFindPlatformIdByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeletePlatformIdTask>> DeletePlatformId(
            const Request::FDeletePlatformIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeletePlatformIdByUserIdentifierTask>> DeletePlatformIdByUserIdentifier(
            const Request::FDeletePlatformIdByUserIdentifierRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeletePlatformIdByUserIdTask>> DeletePlatformIdByUserId(
            const Request::FDeletePlatformIdByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetDataOwnerByUserIdTask>> GetDataOwnerByUserId(
            const Request::FGetDataOwnerByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateDataOwnerByUserIdTask>> UpdateDataOwnerByUserId(
            const Request::FUpdateDataOwnerByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeleteDataOwnerByUserIdTask>> DeleteDataOwnerByUserId(
            const Request::FDeleteDataOwnerByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeRevocationResultsTask>> DescribeRevocationResults(
            const Request::FDescribeRevocationResultsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeRevocationResultsByUserIdTask>> DescribeRevocationResultsByUserId(
            const Request::FDescribeRevocationResultsByUserIdRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetRevocationResultTask>> GetRevocationResult(
            const Request::FGetRevocationResultRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeTakeOverTypeModelsTask>> DescribeTakeOverTypeModels(
            const Request::FDescribeTakeOverTypeModelsRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetTakeOverTypeModelTask>> GetTakeOverTypeModel(
            const Request::FGetTakeOverTypeModelRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDescribeTakeOverTypeModelMastersTask>> DescribeTakeOverTypeModelMasters(
            const Request::FDescribeTakeOverTypeModelMastersRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FCreateTakeOverTypeModelMasterTask>> CreateTakeOverTypeModelMaster(
            const Request::FCreateTakeOverTypeModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetTakeOverTypeModelMasterTask>> GetTakeOverTypeModelMaster(
            const Request::FGetTakeOverTypeModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateTakeOverTypeModelMasterTask>> UpdateTakeOverTypeModelMaster(
            const Request::FUpdateTakeOverTypeModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FDeleteTakeOverTypeModelMasterTask>> DeleteTakeOverTypeModelMaster(
            const Request::FDeleteTakeOverTypeModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FExportMasterTask>> ExportMaster(
            const Request::FExportMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FGetCurrentModelMasterTask>> GetCurrentModelMaster(
            const Request::FGetCurrentModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FPreUpdateCurrentModelMasterTask>> PreUpdateCurrentModelMaster(
            const Request::FPreUpdateCurrentModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateCurrentModelMasterTask>> UpdateCurrentModelMaster(
            const Request::FUpdateCurrentModelMasterRequestPtr Request
        ) const;

        TSharedPtr<FAsyncTask<Task::Rest::FUpdateCurrentModelMasterFromGitHubTask>> UpdateCurrentModelMasterFromGitHub(
            const Request::FUpdateCurrentModelMasterFromGitHubRequestPtr Request
        ) const;
    };
    typedef TSharedPtr<FGs2AccountRestClient, ESPMode::ThreadSafe> FGs2AccountRestClientPtr;
}