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

#include "Log/Result/QueryResourceFlowResult.h"

namespace Gs2::Log::Result
{
    FQueryResourceFlowResult::FQueryResourceFlowResult():
        NodesValue(nullptr),
        LinksValue(nullptr),
        TriggersValue(nullptr),
        AcquiredValue(TOptional<double>()),
        ConsumedValue(TOptional<double>()),
        UnitsValue(TOptional<int64>()),
        MetadataValue(nullptr)
    {
    }

    FQueryResourceFlowResult::FQueryResourceFlowResult(
        const FQueryResourceFlowResult& From
    ):
        NodesValue(From.NodesValue),
        LinksValue(From.LinksValue),
        TriggersValue(From.TriggersValue),
        AcquiredValue(From.AcquiredValue),
        ConsumedValue(From.ConsumedValue),
        UnitsValue(From.UnitsValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FQueryResourceFlowResult> FQueryResourceFlowResult::WithNodes(
        const TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowNode>>> Nodes
    )
    {
        this->NodesValue = Nodes;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowResult> FQueryResourceFlowResult::WithLinks(
        const TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowLink>>> Links
    )
    {
        this->LinksValue = Links;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowResult> FQueryResourceFlowResult::WithTriggers(
        const TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowTrigger>>> Triggers
    )
    {
        this->TriggersValue = Triggers;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowResult> FQueryResourceFlowResult::WithAcquired(
        const TOptional<double> Acquired
    )
    {
        this->AcquiredValue = Acquired;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowResult> FQueryResourceFlowResult::WithConsumed(
        const TOptional<double> Consumed
    )
    {
        this->ConsumedValue = Consumed;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowResult> FQueryResourceFlowResult::WithUnits(
        const TOptional<int64> Units
    )
    {
        this->UnitsValue = Units;
        return SharedThis(this);
    }

    TSharedPtr<FQueryResourceFlowResult> FQueryResourceFlowResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowNode>>> FQueryResourceFlowResult::GetNodes() const
    {
        if (!NodesValue.IsValid())
        {
            return nullptr;
        }
        return NodesValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowLink>>> FQueryResourceFlowResult::GetLinks() const
    {
        if (!LinksValue.IsValid())
        {
            return nullptr;
        }
        return LinksValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FResourceFlowTrigger>>> FQueryResourceFlowResult::GetTriggers() const
    {
        if (!TriggersValue.IsValid())
        {
            return nullptr;
        }
        return TriggersValue;
    }

    TOptional<double> FQueryResourceFlowResult::GetAcquired() const
    {
        return AcquiredValue;
    }

    FString FQueryResourceFlowResult::GetAcquiredString() const
    {
        if (!AcquiredValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%f"), AcquiredValue.GetValue());
    }

    TOptional<double> FQueryResourceFlowResult::GetConsumed() const
    {
        return ConsumedValue;
    }

    FString FQueryResourceFlowResult::GetConsumedString() const
    {
        if (!ConsumedValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%f"), ConsumedValue.GetValue());
    }

    TOptional<int64> FQueryResourceFlowResult::GetUnits() const
    {
        return UnitsValue;
    }

    FString FQueryResourceFlowResult::GetUnitsString() const
    {
        if (!UnitsValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%lld"), UnitsValue.GetValue());
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FQueryResourceFlowResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FQueryResourceFlowResult> FQueryResourceFlowResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FQueryResourceFlowResult>()
            ->WithNodes(Data->HasField(ANSI_TO_TCHAR("nodes")) ? [Data]() -> TSharedPtr<TArray<Model::FResourceFlowNodePtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("nodes")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FResourceFlowNodePtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("nodes")))
                    {
                        v->Add(Model::FResourceFlowNode::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithLinks(Data->HasField(ANSI_TO_TCHAR("links")) ? [Data]() -> TSharedPtr<TArray<Model::FResourceFlowLinkPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("links")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FResourceFlowLinkPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("links")))
                    {
                        v->Add(Model::FResourceFlowLink::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithTriggers(Data->HasField(ANSI_TO_TCHAR("triggers")) ? [Data]() -> TSharedPtr<TArray<Model::FResourceFlowTriggerPtr>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("triggers")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FResourceFlowTriggerPtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("triggers")))
                    {
                        v->Add(Model::FResourceFlowTrigger::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithAcquired(Data->HasField(ANSI_TO_TCHAR("acquired")) ? [Data]() -> TOptional<double>
                {
                    double v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("acquired"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<double>();
                }() : TOptional<double>())
            ->WithConsumed(Data->HasField(ANSI_TO_TCHAR("consumed")) ? [Data]() -> TOptional<double>
                {
                    double v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("consumed"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<double>();
                }() : TOptional<double>())
            ->WithUnits(Data->HasField(ANSI_TO_TCHAR("units")) ? [Data]() -> TOptional<int64>
                {
                    int64 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("units"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int64>();
                }() : TOptional<int64>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FQueryResourceFlowResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (NodesValue != nullptr && NodesValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *NodesValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("nodes"), v);
        }
        if (LinksValue != nullptr && LinksValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *LinksValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("links"), v);
        }
        if (TriggersValue != nullptr && TriggersValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *TriggersValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("triggers"), v);
        }
        if (AcquiredValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("acquired"), AcquiredValue.GetValue());
        }
        if (ConsumedValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("consumed"), ConsumedValue.GetValue());
        }
        if (UnitsValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("units"), FString::Printf(TEXT("%lld"), UnitsValue.GetValue()));
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}