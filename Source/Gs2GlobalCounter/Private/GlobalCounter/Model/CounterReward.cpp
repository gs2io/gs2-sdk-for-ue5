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

#include "GlobalCounter/Model/CounterReward.h"

namespace Gs2::GlobalCounter::Model
{
    FCounterReward::FCounterReward():
        ThresholdValue(TOptional<int64>()),
        AcquireActionsValue(nullptr),
        MinimumContributionValue(TOptional<int64>())
    {
    }

    FCounterReward::FCounterReward(
        const FCounterReward& From
    ):
        ThresholdValue(From.ThresholdValue),
        AcquireActionsValue(From.AcquireActionsValue),
        MinimumContributionValue(From.MinimumContributionValue)
    {
    }

    TSharedPtr<FCounterReward> FCounterReward::WithThreshold(
        const TOptional<int64> Threshold
    )
    {
        this->ThresholdValue = Threshold;
        return SharedThis(this);
    }

    TSharedPtr<FCounterReward> FCounterReward::WithAcquireActions(
        const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> AcquireActions
    )
    {
        this->AcquireActionsValue = AcquireActions;
        return SharedThis(this);
    }

    TSharedPtr<FCounterReward> FCounterReward::WithMinimumContribution(
        const TOptional<int64> MinimumContribution
    )
    {
        this->MinimumContributionValue = MinimumContribution;
        return SharedThis(this);
    }
    TOptional<int64> FCounterReward::GetThreshold() const
    {
        return ThresholdValue;
    }

    FString FCounterReward::GetThresholdString() const
    {
        if (!ThresholdValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), ThresholdValue.GetValue());
    }
    TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> FCounterReward::GetAcquireActions() const
    {
        return AcquireActionsValue;
    }
    TOptional<int64> FCounterReward::GetMinimumContribution() const
    {
        return MinimumContributionValue;
    }

    FString FCounterReward::GetMinimumContributionString() const
    {
        if (!MinimumContributionValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), MinimumContributionValue.GetValue());
    }

    TSharedPtr<FCounterReward> FCounterReward::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCounterReward>()
            ->WithThreshold(Data->HasField(ANSI_TO_TCHAR("threshold")) ? [Data]() -> TOptional<int64>
                {
                    int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("threshold"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int64>();
                }() : TOptional<int64>())
            ->WithAcquireActions(Data->HasField(ANSI_TO_TCHAR("acquireActions")) ? [Data]() -> TSharedPtr<TArray<Model::FAcquireActionPtr>>
                {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("acquireActions")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FAcquireActionPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("acquireActions")))
                    {
                        v->Add(Model::FAcquireAction::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithMinimumContribution(Data->HasField(ANSI_TO_TCHAR("minimumContribution")) ? [Data]() -> TOptional<int64>
                {
                    int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("minimumContribution"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int64>();
                }() : TOptional<int64>());
    }

    TSharedPtr<FJsonObject> FCounterReward::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ThresholdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("threshold"), FString::Printf(TEXT("%lld"), ThresholdValue.GetValue()));
        }
        if (AcquireActionsValue != nullptr && AcquireActionsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *AcquireActionsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("acquireActions"), v);
        }
        if (MinimumContributionValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("minimumContribution"), FString::Printf(TEXT("%lld"), MinimumContributionValue.GetValue()));
        }
        return JsonRootObject;
    }

    FString FCounterReward::TypeName = "CounterReward";
}