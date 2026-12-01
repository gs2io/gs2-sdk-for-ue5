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

#include "Formation/Request/UpdatePropertyFormModelMasterRequest.h"

namespace Gs2::Formation::Request
{
    FUpdatePropertyFormModelMasterRequest::FUpdatePropertyFormModelMasterRequest():
        NamespaceNameValue(TOptional<FString>()),
        PropertyFormModelNameValue(TOptional<FString>()),
        DescriptionValue(TOptional<FString>()),
        MetadataValue(TOptional<FString>()),
        SlotsValue(nullptr),
        EnableUniquePropertyIdValue(TOptional<FString>()),
        UniquePropertyIdRegexValue(TOptional<FString>())
    {
    }

    FUpdatePropertyFormModelMasterRequest::FUpdatePropertyFormModelMasterRequest(
        const FUpdatePropertyFormModelMasterRequest& From
    ):
        NamespaceNameValue(From.NamespaceNameValue),
        PropertyFormModelNameValue(From.PropertyFormModelNameValue),
        DescriptionValue(From.DescriptionValue),
        MetadataValue(From.MetadataValue),
        SlotsValue(From.SlotsValue),
        EnableUniquePropertyIdValue(From.EnableUniquePropertyIdValue),
        UniquePropertyIdRegexValue(From.UniquePropertyIdRegexValue)
    {
    }

    TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequest::WithNamespaceName(
        const TOptional<FString> NamespaceName
    )
    {
        this->NamespaceNameValue = NamespaceName;
        return SharedThis(this);
    }

    TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequest::WithPropertyFormModelName(
        const TOptional<FString> PropertyFormModelName
    )
    {
        this->PropertyFormModelNameValue = PropertyFormModelName;
        return SharedThis(this);
    }

    TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequest::WithDescription(
        const TOptional<FString> Description
    )
    {
        this->DescriptionValue = Description;
        return SharedThis(this);
    }

    TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequest::WithMetadata(
        const TOptional<FString> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequest::WithSlots(
        const TSharedPtr<TArray<TSharedPtr<Model::FSlotModel>>> Slots
    )
    {
        this->SlotsValue = Slots;
        return SharedThis(this);
    }

    TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequest::WithEnableUniquePropertyId(
        const TOptional<FString> EnableUniquePropertyId
    )
    {
        this->EnableUniquePropertyIdValue = EnableUniquePropertyId;
        return SharedThis(this);
    }

    TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequest::WithUniquePropertyIdRegex(
        const TOptional<FString> UniquePropertyIdRegex
    )
    {
        this->UniquePropertyIdRegexValue = UniquePropertyIdRegex;
        return SharedThis(this);
    }

    TOptional<FString> FUpdatePropertyFormModelMasterRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FUpdatePropertyFormModelMasterRequest::GetNamespaceName() const
    {
        return NamespaceNameValue;
    }

    TOptional<FString> FUpdatePropertyFormModelMasterRequest::GetPropertyFormModelName() const
    {
        return PropertyFormModelNameValue;
    }

    TOptional<FString> FUpdatePropertyFormModelMasterRequest::GetDescription() const
    {
        return DescriptionValue;
    }

    TOptional<FString> FUpdatePropertyFormModelMasterRequest::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FSlotModel>>> FUpdatePropertyFormModelMasterRequest::GetSlots() const
    {
        if (!SlotsValue.IsValid())
        {
            return nullptr;
        }
        return SlotsValue;
    }

    TOptional<FString> FUpdatePropertyFormModelMasterRequest::GetEnableUniquePropertyId() const
    {
        return EnableUniquePropertyIdValue;
    }

    TOptional<FString> FUpdatePropertyFormModelMasterRequest::GetUniquePropertyIdRegex() const
    {
        return UniquePropertyIdRegexValue;
    }

    TSharedPtr<FUpdatePropertyFormModelMasterRequest> FUpdatePropertyFormModelMasterRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FUpdatePropertyFormModelMasterRequest>()
            ->WithContextStack(Data->HasField(ANSI_TO_TCHAR("contextStack")) ? TOptional<FString>(Data->GetStringField(ANSI_TO_TCHAR("contextStack"))) : TOptional<FString>())
            ->WithNamespaceName(Data->HasField(ANSI_TO_TCHAR("namespaceName")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("namespaceName"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithPropertyFormModelName(Data->HasField(ANSI_TO_TCHAR("propertyFormModelName")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("propertyFormModelName"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithDescription(Data->HasField(ANSI_TO_TCHAR("description")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("description"), v))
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
          ->WithSlots(Data->HasField(ANSI_TO_TCHAR("slots")) ? [Data]() -> TSharedPtr<TArray<Model::FSlotModelPtr>>
              {
                  if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("slots")))
                  {
                      return nullptr;
                  }
                  auto v = MakeShared<TArray<Model::FSlotModelPtr>>();
                  for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("slots")))
                      {
                      v->Add(Model::FSlotModel::FromJson(JsonObjectValue->AsObject()));
                      }
                  return v;
              }() : nullptr)
            ->WithEnableUniquePropertyId(Data->HasField(ANSI_TO_TCHAR("enableUniquePropertyId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("enableUniquePropertyId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithUniquePropertyIdRegex(Data->HasField(ANSI_TO_TCHAR("uniquePropertyIdRegex")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("uniquePropertyIdRegex"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FUpdatePropertyFormModelMasterRequest::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ContextStackValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("contextStack"), ContextStackValue.GetValue());
        }
        if (NamespaceNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("namespaceName"), NamespaceNameValue.GetValue());
        }
        if (PropertyFormModelNameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("propertyFormModelName"), PropertyFormModelNameValue.GetValue());
        }
        if (DescriptionValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("description"), DescriptionValue.GetValue());
        }
        if (MetadataValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("metadata"), MetadataValue.GetValue());
        }
        if (SlotsValue != nullptr && SlotsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *SlotsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("slots"), v);
        }
        if (EnableUniquePropertyIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("enableUniquePropertyId"), EnableUniquePropertyIdValue.GetValue());
        }
        if (UniquePropertyIdRegexValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("uniquePropertyIdRegex"), UniquePropertyIdRegexValue.GetValue());
        }
        return JsonRootObject;
    }
}