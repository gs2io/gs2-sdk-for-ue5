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

#include "Distributor/Request/DescribeMasterDataRequest.h"

namespace Gs2::Distributor::Request
{
    FDescribeMasterDataRequest::FDescribeMasterDataRequest():
        TargetsValue(nullptr),
        PageTokenValue(TOptional<FString>())
    {
    }

    FDescribeMasterDataRequest::FDescribeMasterDataRequest(
        const FDescribeMasterDataRequest& From
    ):
        TargetsValue(From.TargetsValue),
        PageTokenValue(From.PageTokenValue)
    {
    }

    TSharedPtr<FDescribeMasterDataRequest> FDescribeMasterDataRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeMasterDataRequest> FDescribeMasterDataRequest::WithTargets(
        const TSharedPtr<TArray<TSharedPtr<Model::FMasterDataTarget>>> Targets
    )
    {
        this->TargetsValue = Targets;
        return SharedThis(this);
    }

    TSharedPtr<FDescribeMasterDataRequest> FDescribeMasterDataRequest::WithPageToken(
        const TOptional<FString> PageToken
    )
    {
        this->PageTokenValue = PageToken;
        return SharedThis(this);
    }

    TOptional<FString> FDescribeMasterDataRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TSharedPtr<TArray<TSharedPtr<Model::FMasterDataTarget>>> FDescribeMasterDataRequest::GetTargets() const
    {
        if (!TargetsValue.IsValid())
        {
            return nullptr;
        }
        return TargetsValue;
    }

    TOptional<FString> FDescribeMasterDataRequest::GetPageToken() const
    {
        return PageTokenValue;
    }

    TSharedPtr<FDescribeMasterDataRequest> FDescribeMasterDataRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FDescribeMasterDataRequest>()
            ->WithContextStack(Data->HasField(ANSI_TO_TCHAR("contextStack")) ? TOptional<FString>(Data->GetStringField(ANSI_TO_TCHAR("contextStack"))) : TOptional<FString>())
          ->WithTargets(Data->HasField(ANSI_TO_TCHAR("targets")) ? [Data]() -> TSharedPtr<TArray<Model::FMasterDataTargetPtr>>
              {
                  if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("targets")))
                  {
                      return nullptr;
                  }
                  auto v = MakeShared<TArray<Model::FMasterDataTargetPtr>>();
                  for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("targets")))
                      {
                      v->Add(Model::FMasterDataTarget::FromJson(JsonObjectValue->AsObject()));
                      }
                  return v;
              }() : nullptr)
            ->WithPageToken(Data->HasField(ANSI_TO_TCHAR("pageToken")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("pageToken"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>());
    }

    TSharedPtr<FJsonObject> FDescribeMasterDataRequest::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ContextStackValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("contextStack"), ContextStackValue.GetValue());
        }
        if (TargetsValue != nullptr && TargetsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *TargetsValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("targets"), v);
        }
        if (PageTokenValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("pageToken"), PageTokenValue.GetValue());
        }
        return JsonRootObject;
    }
}