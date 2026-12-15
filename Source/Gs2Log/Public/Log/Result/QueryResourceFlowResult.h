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
#include "Core/Model/ResultMetadata.h"
#include "../Model/ResourceFlowNode.h"
#include "../Model/ResourceFlowLink.h"
#include "../Model/ResourceFlowTrigger.h"

namespace Gs2::Log::Result
{
    class GS2LOG_API FQueryResourceFlowResult final : public TSharedFromThis<FQueryResourceFlowResult>
    {
        TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowNode>>> NodesValue;
        TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowLink>>> LinksValue;
        TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowTrigger>>> TriggersValue;
        TOptional<double> AcquiredValue;
        TOptional<double> ConsumedValue;
        TOptional<int64> UnitsValue;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> MetadataValue;
        
    public:
        
        FQueryResourceFlowResult();
        FQueryResourceFlowResult(
            const FQueryResourceFlowResult& From
        );
        ~FQueryResourceFlowResult() = default;

        TSharedPtr<FQueryResourceFlowResult> WithNodes(const TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowNode>>> Nodes);
        TSharedPtr<FQueryResourceFlowResult> WithLinks(const TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowLink>>> Links);
        TSharedPtr<FQueryResourceFlowResult> WithTriggers(const TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowTrigger>>> Triggers);
        TSharedPtr<FQueryResourceFlowResult> WithAcquired(const TOptional<double> Acquired);
        TSharedPtr<FQueryResourceFlowResult> WithConsumed(const TOptional<double> Consumed);
        TSharedPtr<FQueryResourceFlowResult> WithUnits(const TOptional<int64> Units);
        TSharedPtr<FQueryResourceFlowResult> WithMetadata(const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata);

        TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowNode>>> GetNodes() const;
        TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowLink>>> GetLinks() const;
        TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowTrigger>>> GetTriggers() const;
        TOptional<double> GetAcquired() const;
        FString GetAcquiredString() const;
        TOptional<double> GetConsumed() const;
        FString GetConsumedString() const;
        TOptional<int64> GetUnits() const;
        FString GetUnitsString() const;
        TSharedPtr<Gs2::Core::Model::FResultMetadata> GetMetadata() const;

        static TSharedPtr<FQueryResourceFlowResult> FromJson(const TSharedPtr<FJsonObject> Data);
        TSharedPtr<FJsonObject> ToJson() const;
    };
    typedef TSharedPtr<FQueryResourceFlowResult, ESPMode::ThreadSafe> FQueryResourceFlowResultPtr;
}