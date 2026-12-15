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

#include "Distributor/Result/IfExpressionByStampTaskResult.h"

namespace Gs2::Distributor::Result
{
    FIfExpressionByStampTaskResult::FIfExpressionByStampTaskResult():
        ItemValue(nullptr),
        ExpressionResultValue(TOptional<bool>()),
        NewContextStackValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FIfExpressionByStampTaskResult::FIfExpressionByStampTaskResult(
        const FIfExpressionByStampTaskResult& From
    ):
        ItemValue(From.ItemValue),
        ExpressionResultValue(From.ExpressionResultValue),
        NewContextStackValue(From.NewContextStackValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FIfExpressionByStampTaskResult> FIfExpressionByStampTaskResult::WithItem(
        const TSharedPtr<Model::FTransactionResult> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FIfExpressionByStampTaskResult> FIfExpressionByStampTaskResult::WithExpressionResult(
        const TOptional<bool> ExpressionResult
    )
    {
        this->ExpressionResultValue = ExpressionResult;
        return SharedThis(this);
    }

    TSharedPtr<FIfExpressionByStampTaskResult> FIfExpressionByStampTaskResult::WithNewContextStack(
        const TOptional<FString> NewContextStack
    )
    {
        this->NewContextStackValue = NewContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FIfExpressionByStampTaskResult> FIfExpressionByStampTaskResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FTransactionResult> FIfExpressionByStampTaskResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TOptional<bool> FIfExpressionByStampTaskResult::GetExpressionResult() const
    {
        return ExpressionResultValue;
    }

    FString FIfExpressionByStampTaskResult::GetExpressionResultString() const
    {
        if (!ExpressionResultValue.IsSet())
        {
            return FString("null");
        }
        return FString(ExpressionResultValue.GetValue() ? "true" : "false");
    }

    TOptional<FString> FIfExpressionByStampTaskResult::GetNewContextStack() const
    {
        return NewContextStackValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FIfExpressionByStampTaskResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FIfExpressionByStampTaskResult> FIfExpressionByStampTaskResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FIfExpressionByStampTaskResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FTransactionResultPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FTransactionResult::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
            ->WithExpressionResult(Data->HasField(ANSI_TO_TCHAR("expressionResult")) ? [Data]() -> TOptional<bool>
                {
                    bool v;
                    if (Data->TryGetBoolField(ANSI_TO_TCHAR("expressionResult"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<bool>();
                }() : TOptional<bool>())
            ->WithNewContextStack(Data->HasField(ANSI_TO_TCHAR("newContextStack")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("newContextStack"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FIfExpressionByStampTaskResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
        }
        if (ExpressionResultValue.IsSet())
        {
            JsonRootObject->SetBoolField(TEXT("expressionResult"), ExpressionResultValue.GetValue());
        }
        if (NewContextStackValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("newContextStack"), NewContextStackValue.GetValue());
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}