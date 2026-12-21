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

#include "SeasonRating/Model/TierModel.h"

namespace Gs2::SeasonRating::Model
{
    FTierModel::FTierModel():
        MetadataValue(TOptional<FString>()),
        RaiseRankBonusValue(TOptional<int32>()),
        EntryFeeValue(TOptional<int32>()),
        MinimumChangePointValue(TOptional<int32>()),
        MaximumChangePointValue(TOptional<int32>()),
        RewardAcquireActionsValue(nullptr)
    {
    }

    FTierModel::FTierModel(
        const FTierModel& From
    ):
        MetadataValue(From.MetadataValue),
        RaiseRankBonusValue(From.RaiseRankBonusValue),
        EntryFeeValue(From.EntryFeeValue),
        MinimumChangePointValue(From.MinimumChangePointValue),
        MaximumChangePointValue(From.MaximumChangePointValue),
        RewardAcquireActionsValue(From.RewardAcquireActionsValue)
    {
    }

    TSharedPtr<FTierModel> FTierModel::WithMetadata(
        const TOptional<FString> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<FTierModel> FTierModel::WithRaiseRankBonus(
        const TOptional<int32> RaiseRankBonus
    )
    {
        this->RaiseRankBonusValue = RaiseRankBonus;
        return SharedThis(this);
    }

    TSharedPtr<FTierModel> FTierModel::WithEntryFee(
        const TOptional<int32> EntryFee
    )
    {
        this->EntryFeeValue = EntryFee;
        return SharedThis(this);
    }

    TSharedPtr<FTierModel> FTierModel::WithMinimumChangePoint(
        const TOptional<int32> MinimumChangePoint
    )
    {
        this->MinimumChangePointValue = MinimumChangePoint;
        return SharedThis(this);
    }

    TSharedPtr<FTierModel> FTierModel::WithMaximumChangePoint(
        const TOptional<int32> MaximumChangePoint
    )
    {
        this->MaximumChangePointValue = MaximumChangePoint;
        return SharedThis(this);
    }

    TSharedPtr<FTierModel> FTierModel::WithRewardAcquireActions(
        const TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> RewardAcquireActions
    )
    {
        this->RewardAcquireActionsValue = RewardAcquireActions;
        return SharedThis(this);
    }
    TOptional<FString> FTierModel::GetMetadata() const
    {
        return MetadataValue;
    }
    TOptional<int32> FTierModel::GetRaiseRankBonus() const
    {
        return RaiseRankBonusValue;
    }

    FString FTierModel::GetRaiseRankBonusString() const
    {
        if (!RaiseRankBonusValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), RaiseRankBonusValue.GetValue());
    }
    TOptional<int32> FTierModel::GetEntryFee() const
    {
        return EntryFeeValue;
    }

    FString FTierModel::GetEntryFeeString() const
    {
        if (!EntryFeeValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), EntryFeeValue.GetValue());
    }
    TOptional<int32> FTierModel::GetMinimumChangePoint() const
    {
        return MinimumChangePointValue;
    }

    FString FTierModel::GetMinimumChangePointString() const
    {
        if (!MinimumChangePointValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), MinimumChangePointValue.GetValue());
    }
    TOptional<int32> FTierModel::GetMaximumChangePoint() const
    {
        return MaximumChangePointValue;
    }

    FString FTierModel::GetMaximumChangePointString() const
    {
        if (!MaximumChangePointValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), MaximumChangePointValue.GetValue());
    }
    TSharedPtr<TArray<TSharedPtr<Model::FAcquireAction>>> FTierModel::GetRewardAcquireActions() const
    {
        return RewardAcquireActionsValue;
    }

    TSharedPtr<FTierModel> FTierModel::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FTierModel>()
            ->WithMetadata(Data->HasField(ANSI_TO_TCHAR("metadata")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("metadata"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithRaiseRankBonus(Data->HasField(ANSI_TO_TCHAR("raiseRankBonus")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("raiseRankBonus"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithEntryFee(Data->HasField(ANSI_TO_TCHAR("entryFee")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("entryFee"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithMinimumChangePoint(Data->HasField(ANSI_TO_TCHAR("minimumChangePoint")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("minimumChangePoint"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithMaximumChangePoint(Data->HasField(ANSI_TO_TCHAR("maximumChangePoint")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("maximumChangePoint"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithRewardAcquireActions(Data->HasField(ANSI_TO_TCHAR("rewardAcquireActions")) ? [Data]() -> TSharedPtr<TArray<Model::FAcquireActionPtr>>
                {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("rewardAcquireActions")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FAcquireActionPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("rewardAcquireActions")))
                    {
                        v->Add(Model::FAcquireAction::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr);
    }

    TSharedPtr<FJsonObject> FTierModel::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (MetadataValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("metadata"), MetadataValue.GetValue());
        }
        if (RaiseRankBonusValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("raiseRankBonus"), RaiseRankBonusValue.GetValue());
        }
        if (EntryFeeValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("entryFee"), EntryFeeValue.GetValue());
        }
        if (MinimumChangePointValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("minimumChangePoint"), MinimumChangePointValue.GetValue());
        }
        if (MaximumChangePointValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("maximumChangePoint"), MaximumChangePointValue.GetValue());
        }
        if (RewardAcquireActionsValue != nullptr && RewardAcquireActionsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *RewardAcquireActionsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("rewardAcquireActions"), v);
        }
        return JsonRootObject;
    }

    FString FTierModel::TypeName = "TierModel";
}