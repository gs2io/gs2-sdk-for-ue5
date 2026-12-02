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

#include "Experience/Model/LevelSyncSetting.h"

namespace Gs2::Experience::Model
{
    FLevelSyncSetting::FLevelSyncSetting():
        SourceCountValue(TOptional<int32>()),
        InitialCapacityValue(TOptional<int32>()),
        MaxCapacityValue(TOptional<int32>()),
        ExceedRankCapValue(TOptional<FString>())
    {
    }

    FLevelSyncSetting::FLevelSyncSetting(
        const FLevelSyncSetting& From
    ):
        SourceCountValue(From.SourceCountValue),
        InitialCapacityValue(From.InitialCapacityValue),
        MaxCapacityValue(From.MaxCapacityValue),
        ExceedRankCapValue(From.ExceedRankCapValue)
    {
    }

    TSharedPtr<FLevelSyncSetting> FLevelSyncSetting::WithSourceCount(
        const TOptional<int32> SourceCount
    )
    {
        this->SourceCountValue = SourceCount;
        return SharedThis(this);
    }

    TSharedPtr<FLevelSyncSetting> FLevelSyncSetting::WithInitialCapacity(
        const TOptional<int32> InitialCapacity
    )
    {
        this->InitialCapacityValue = InitialCapacity;
        return SharedThis(this);
    }

    TSharedPtr<FLevelSyncSetting> FLevelSyncSetting::WithMaxCapacity(
        const TOptional<int32> MaxCapacity
    )
    {
        this->MaxCapacityValue = MaxCapacity;
        return SharedThis(this);
    }

    TSharedPtr<FLevelSyncSetting> FLevelSyncSetting::WithExceedRankCap(
        const TOptional<FString> ExceedRankCap
    )
    {
        this->ExceedRankCapValue = ExceedRankCap;
        return SharedThis(this);
    }
    TOptional<int32> FLevelSyncSetting::GetSourceCount() const
    {
        return SourceCountValue;
    }

    FString FLevelSyncSetting::GetSourceCountString() const
    {
        if (!SourceCountValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), SourceCountValue.GetValue());
    }
    TOptional<int32> FLevelSyncSetting::GetInitialCapacity() const
    {
        return InitialCapacityValue;
    }

    FString FLevelSyncSetting::GetInitialCapacityString() const
    {
        if (!InitialCapacityValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), InitialCapacityValue.GetValue());
    }
    TOptional<int32> FLevelSyncSetting::GetMaxCapacity() const
    {
        return MaxCapacityValue;
    }

    FString FLevelSyncSetting::GetMaxCapacityString() const
    {
        if (!MaxCapacityValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), MaxCapacityValue.GetValue());
    }
    TOptional<FString> FLevelSyncSetting::GetExceedRankCap() const
    {
        return ExceedRankCapValue;
    }

    TSharedPtr<FLevelSyncSetting> FLevelSyncSetting::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FLevelSyncSetting>()
            ->WithSourceCount(Data->HasField(ANSI_TO_TCHAR("sourceCount")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("sourceCount"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithInitialCapacity(Data->HasField(ANSI_TO_TCHAR("initialCapacity")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("initialCapacity"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithMaxCapacity(Data->HasField(ANSI_TO_TCHAR("maxCapacity")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("maxCapacity"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithExceedRankCap(Data->HasField(ANSI_TO_TCHAR("exceedRankCap")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("exceedRankCap"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FLevelSyncSetting::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (SourceCountValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("sourceCount"), SourceCountValue.GetValue());
        }
        if (InitialCapacityValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("initialCapacity"), InitialCapacityValue.GetValue());
        }
        if (MaxCapacityValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("maxCapacity"), MaxCapacityValue.GetValue());
        }
        if (ExceedRankCapValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("exceedRankCap"), ExceedRankCapValue.GetValue());
        }
        return JsonRootObject;
    }

    FString FLevelSyncSetting::TypeName = "LevelSyncSetting";
}