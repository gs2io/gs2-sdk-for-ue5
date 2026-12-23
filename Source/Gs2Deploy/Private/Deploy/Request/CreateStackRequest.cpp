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

#include "Deploy/Request/CreateStackRequest.h"

namespace Gs2::Deploy::Request
{
    FCreateStackRequest::FCreateStackRequest():
        NameValue(TOptional<FString>()),
        DescriptionValue(TOptional<FString>()),
        ModeValue(TOptional<FString>()),
        TemplateValue(TOptional<FString>()),
        UploadTokenValue(TOptional<FString>()),
        ParametersValue(nullptr)
    {
    }

    FCreateStackRequest::FCreateStackRequest(
        const FCreateStackRequest& From
    ):
        NameValue(From.NameValue),
        DescriptionValue(From.DescriptionValue),
        ModeValue(From.ModeValue),
        TemplateValue(From.TemplateValue),
        UploadTokenValue(From.UploadTokenValue),
        ParametersValue(From.ParametersValue)
    {
    }

    TSharedPtr<FCreateStackRequest> FCreateStackRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FCreateStackRequest> FCreateStackRequest::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FCreateStackRequest> FCreateStackRequest::WithDescription(
        const TOptional<FString> Description
    )
    {
        this->DescriptionValue = Description;
        return SharedThis(this);
    }

    TSharedPtr<FCreateStackRequest> FCreateStackRequest::WithMode(
        const TOptional<FString> Mode
    )
    {
        this->ModeValue = Mode;
        return SharedThis(this);
    }

    TSharedPtr<FCreateStackRequest> FCreateStackRequest::WithTemplate(
        const TOptional<FString> Template
    )
    {
        this->TemplateValue = Template;
        return SharedThis(this);
    }

    TSharedPtr<FCreateStackRequest> FCreateStackRequest::WithUploadToken(
        const TOptional<FString> UploadToken
    )
    {
        this->UploadTokenValue = UploadToken;
        return SharedThis(this);
    }

    TSharedPtr<FCreateStackRequest> FCreateStackRequest::WithParameters(
        const TSharedPtr<TArray<TSharedPtr<Model::FStackParameter>>> Parameters
    )
    {
        this->ParametersValue = Parameters;
        return SharedThis(this);
    }

    TOptional<FString> FCreateStackRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FCreateStackRequest::GetName() const
    {
        return NameValue;
    }

    TOptional<FString> FCreateStackRequest::GetDescription() const
    {
        return DescriptionValue;
    }

    TOptional<FString> FCreateStackRequest::GetMode() const
    {
        return ModeValue;
    }

    TOptional<FString> FCreateStackRequest::GetTemplate() const
    {
        return TemplateValue;
    }

    TOptional<FString> FCreateStackRequest::GetUploadToken() const
    {
        return UploadTokenValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FStackParameter>>> FCreateStackRequest::GetParameters() const
    {
        if (!ParametersValue.IsValid())
        {
            return nullptr;
        }
        return ParametersValue;
    }

    TSharedPtr<FCreateStackRequest> FCreateStackRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCreateStackRequest>()
            ->WithContextStack(Data->HasField(ANSI_TO_TCHAR("contextStack")) ? TOptional<FString>(Data->GetStringField(ANSI_TO_TCHAR("contextStack"))) : TOptional<FString>())
            ->WithName(Data->HasField(ANSI_TO_TCHAR("name")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("name"), v))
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
            ->WithMode(Data->HasField(ANSI_TO_TCHAR("mode")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("mode"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithTemplate(Data->HasField(ANSI_TO_TCHAR("template")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("template"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithUploadToken(Data->HasField(ANSI_TO_TCHAR("uploadToken")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("uploadToken"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
          ->WithParameters(Data->HasField(ANSI_TO_TCHAR("parameters")) ? [Data]() -> TSharedPtr<TArray<Model::FStackParameterPtr>>
              {
                  if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("parameters")))
                  {
                      return nullptr;
                  }
                  auto v = MakeShared<TArray<Model::FStackParameterPtr>>();
                  for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("parameters")))
                      {
                      v->Add(Model::FStackParameter::FromJson(JsonObjectValue->AsObject()));
                      }
                  return v;
              }() : nullptr);
    }

    TSharedPtr<FJsonObject> FCreateStackRequest::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ContextStackValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("contextStack"), ContextStackValue.GetValue());
        }
        if (NameValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("name"), NameValue.GetValue());
        }
        if (DescriptionValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("description"), DescriptionValue.GetValue());
        }
        if (ModeValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("mode"), ModeValue.GetValue());
        }
        if (TemplateValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("template"), TemplateValue.GetValue());
        }
        if (UploadTokenValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("uploadToken"), UploadTokenValue.GetValue());
        }
        if (ParametersValue != nullptr && ParametersValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *ParametersValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("parameters"), v);
        }
        return JsonRootObject;
    }
}