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

#include "Version/Model/Maintenance.h"

namespace Gs2::Version::Model
{
    FMaintenance::FMaintenance():
        NameValue(TOptional<FString>()),
        MetadataValue(TOptional<FString>()),
        StopsAllApisValue(TOptional<bool>()),
        EndAtValue(TOptional<int64>())
    {
    }

    FMaintenance::FMaintenance(
        const FMaintenance& From
    ):
        NameValue(From.NameValue),
        MetadataValue(From.MetadataValue),
        StopsAllApisValue(From.StopsAllApisValue),
        EndAtValue(From.EndAtValue)
    {
    }

    TSharedPtr<FMaintenance> FMaintenance::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FMaintenance> FMaintenance::WithMetadata(
        const TOptional<FString> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<FMaintenance> FMaintenance::WithStopsAllApis(
        const TOptional<bool> StopsAllApis
    )
    {
        this->StopsAllApisValue = StopsAllApis;
        return SharedThis(this);
    }

    TSharedPtr<FMaintenance> FMaintenance::WithEndAt(
        const TOptional<int64> EndAt
    )
    {
        this->EndAtValue = EndAt;
        return SharedThis(this);
    }
    TOptional<FString> FMaintenance::GetName() const
    {
        return NameValue;
    }
    TOptional<FString> FMaintenance::GetMetadata() const
    {
        return MetadataValue;
    }
    TOptional<bool> FMaintenance::GetStopsAllApis() const
    {
        return StopsAllApisValue;
    }

    FString FMaintenance::GetStopsAllApisString() const
    {
        if (!StopsAllApisValue.IsSet())
        {
            return FString("null");
        }
        return FString(StopsAllApisValue.GetValue() ? "true" : "false");
    }
    TOptional<int64> FMaintenance::GetEndAt() const
    {
        return EndAtValue;
    }

    FString FMaintenance::GetEndAtString() const
    {
        if (!EndAtValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), EndAtValue.GetValue());
    }

    TSharedPtr<FMaintenance> FMaintenance::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FMaintenance>()
            ->WithName(Data->HasField(ANSI_TO_TCHAR("name")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("name"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasField(ANSI_TO_TCHAR("metadata")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("metadata"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithStopsAllApis(Data->HasField(ANSI_TO_TCHAR("stopsAllApis")) ? [Data]() -> TOptional<bool>
                {
                    bool v;
                    if (Data->TryGetBoolField(ANSI_TO_TCHAR("stopsAllApis"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<bool>();
                }() : TOptional<bool>())
            ->WithEndAt(Data->HasField(ANSI_TO_TCHAR("endAt")) ? [Data]() -> TOptional<int64>
                {
                    int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("endAt"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int64>();
                }() : TOptional<int64>());
    }

    TSharedPtr<FJsonObject> FMaintenance::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (NameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("name"), NameValue.GetValue());
        }
        if (MetadataValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("metadata"), MetadataValue.GetValue());
        }
        if (StopsAllApisValue.IsSet())
        {
            JsonRootObject->SetBoolField(TEXT("stopsAllApis"), StopsAllApisValue.GetValue());
        }
        if (EndAtValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("endAt"), FString::Printf(TEXT("%lld"), EndAtValue.GetValue()));
        }
        return JsonRootObject;
    }

    FString FMaintenance::TypeName = "Maintenance";
}