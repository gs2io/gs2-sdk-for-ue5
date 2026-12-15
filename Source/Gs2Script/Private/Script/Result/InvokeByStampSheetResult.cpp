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

#include "Script/Result/InvokeByStampSheetResult.h"

namespace Gs2::Script::Result
{
    FInvokeByStampSheetResult::FInvokeByStampSheetResult():
        CodeValue(TOptional<int32>()),
        ResultValue(TOptional<FString>()),
        TransactionValue(nullptr),
        RandomStatusValue(nullptr),
        AtomicCommitValue(TOptional<bool>()),
        TransactionResultValue(nullptr),
        ExecuteTimeValue(TOptional<int32>()),
        ChargedValue(TOptional<int32>()),
        OutputValue(nullptr),
        MetadataValue(nullptr)
    {
    }

    FInvokeByStampSheetResult::FInvokeByStampSheetResult(
        const FInvokeByStampSheetResult& From
    ):
        CodeValue(From.CodeValue),
        ResultValue(From.ResultValue),
        TransactionValue(From.TransactionValue),
        RandomStatusValue(From.RandomStatusValue),
        AtomicCommitValue(From.AtomicCommitValue),
        TransactionResultValue(From.TransactionResultValue),
        ExecuteTimeValue(From.ExecuteTimeValue),
        ChargedValue(From.ChargedValue),
        OutputValue(From.OutputValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithCode(
        const TOptional<int32> Code
    )
    {
        this->CodeValue = Code;
        return SharedThis(this);
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithResult(
        const TOptional<FString> Result
    )
    {
        this->ResultValue = Result;
        return SharedThis(this);
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithTransaction(
        const TSharedPtr<Model::FTransaction> Transaction
    )
    {
        this->TransactionValue = Transaction;
        return SharedThis(this);
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithRandomStatus(
        const TSharedPtr<Model::FRandomStatus> RandomStatus
    )
    {
        this->RandomStatusValue = RandomStatus;
        return SharedThis(this);
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithAtomicCommit(
        const TOptional<bool> AtomicCommit
    )
    {
        this->AtomicCommitValue = AtomicCommit;
        return SharedThis(this);
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithTransactionResult(
        const TSharedPtr<Gs2::Core::Model::FTransactionResult> TransactionResult
    )
    {
        this->TransactionResultValue = TransactionResult;
        return SharedThis(this);
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithExecuteTime(
        const TOptional<int32> ExecuteTime
    )
    {
        this->ExecuteTimeValue = ExecuteTime;
        return SharedThis(this);
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithCharged(
        const TOptional<int32> Charged
    )
    {
        this->ChargedValue = Charged;
        return SharedThis(this);
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithOutput(
        const TSharedPtr<TArray<FString>> Output
    )
    {
        this->OutputValue = Output;
        return SharedThis(this);
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TOptional<int32> FInvokeByStampSheetResult::GetCode() const
    {
        return CodeValue;
    }

    FString FInvokeByStampSheetResult::GetCodeString() const
    {
        if (!CodeValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), CodeValue.GetValue());
    }

    TOptional<FString> FInvokeByStampSheetResult::GetResult() const
    {
        return ResultValue;
    }

    TSharedPtr<Model::FTransaction> FInvokeByStampSheetResult::GetTransaction() const
    {
        if (!TransactionValue.IsValid())
        {
            return nullptr;
        }
        return TransactionValue;
    }

    TSharedPtr<Model::FRandomStatus> FInvokeByStampSheetResult::GetRandomStatus() const
    {
        if (!RandomStatusValue.IsValid())
        {
            return nullptr;
        }
        return RandomStatusValue;
    }

    TOptional<bool> FInvokeByStampSheetResult::GetAtomicCommit() const
    {
        return AtomicCommitValue;
    }

    FString FInvokeByStampSheetResult::GetAtomicCommitString() const
    {
        if (!AtomicCommitValue.IsSet())
        {
            return FString("null");
        }
        return FString(AtomicCommitValue.GetValue() ? "true" : "false");
    }

    TSharedPtr<Gs2::Core::Model::FTransactionResult> FInvokeByStampSheetResult::GetTransactionResult() const
    {
        if (!TransactionResultValue.IsValid())
        {
            return nullptr;
        }
        return TransactionResultValue;
    }

    TOptional<int32> FInvokeByStampSheetResult::GetExecuteTime() const
    {
        return ExecuteTimeValue;
    }

    FString FInvokeByStampSheetResult::GetExecuteTimeString() const
    {
        if (!ExecuteTimeValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), ExecuteTimeValue.GetValue());
    }

    TOptional<int32> FInvokeByStampSheetResult::GetCharged() const
    {
        return ChargedValue;
    }

    FString FInvokeByStampSheetResult::GetChargedString() const
    {
        if (!ChargedValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), ChargedValue.GetValue());
    }

    TSharedPtr<TArray<FString>> FInvokeByStampSheetResult::GetOutput() const
    {
        if (!OutputValue.IsValid())
        {
            return nullptr;
        }
        return OutputValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FInvokeByStampSheetResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FInvokeByStampSheetResult> FInvokeByStampSheetResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FInvokeByStampSheetResult>()
            ->WithCode(Data->HasField(ANSI_TO_TCHAR("code")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("code"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithResult(Data->HasField(ANSI_TO_TCHAR("result")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("result"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithTransaction(Data->HasField(ANSI_TO_TCHAR("transaction")) ? [Data]() -> Model::FTransactionPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("transaction")))
                    {
                        return nullptr;
                    }
                    return Model::FTransaction::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("transaction")));
                 }() : nullptr)
            ->WithRandomStatus(Data->HasField(ANSI_TO_TCHAR("randomStatus")) ? [Data]() -> Model::FRandomStatusPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("randomStatus")))
                    {
                        return nullptr;
                    }
                    return Model::FRandomStatus::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("randomStatus")));
                 }() : nullptr)
            ->WithAtomicCommit(Data->HasField(ANSI_TO_TCHAR("atomicCommit")) ? [Data]() -> TOptional<bool>
                {
                    bool v;
                    if (Data->TryGetBoolField(ANSI_TO_TCHAR("atomicCommit"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<bool>();
                }() : TOptional<bool>())
            ->WithTransactionResult(Data->HasField(ANSI_TO_TCHAR("transactionResult")) ? [Data]() -> Gs2::Core::Model::FTransactionResultPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("transactionResult")))
                    {
                        return nullptr;
                    }
                    return Gs2::Core::Model::FTransactionResult::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("transactionResult")));
                 }() : nullptr)
            ->WithExecuteTime(Data->HasField(ANSI_TO_TCHAR("executeTime")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("executeTime"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithCharged(Data->HasField(ANSI_TO_TCHAR("charged")) ? [Data]() -> TOptional<int32>
                {
                    int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("charged"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<int32>();
                }() : TOptional<int32>())
            ->WithOutput(Data->HasField(ANSI_TO_TCHAR("output")) ? [Data]() -> TSharedPtr<TArray<FString>>
                 {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("output")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<FString>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("output")))
                    {
                        v->Add(JsonObjectValue->AsString());
                    }
                    return v;
                 }() : nullptr)
            ->WithMetadata(Data->HasTypedField<EJson::Object>(ANSI_TO_TCHAR("metadata"))
                ? Gs2::Core::Model::FResultMetadata::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("metadata")))
                : nullptr);
    }

    TSharedPtr<FJsonObject> FInvokeByStampSheetResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (CodeValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("code"), CodeValue.GetValue());
        }
        if (ResultValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("result"), ResultValue.GetValue());
        }
        if (TransactionValue != nullptr && TransactionValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("transaction"), TransactionValue->ToJson());
        }
        if (RandomStatusValue != nullptr && RandomStatusValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("randomStatus"), RandomStatusValue->ToJson());
        }
        if (AtomicCommitValue.IsSet())
        {
            JsonRootObject->SetBoolField(TEXT("atomicCommit"), AtomicCommitValue.GetValue());
        }
        if (TransactionResultValue != nullptr && TransactionResultValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("transactionResult"), TransactionResultValue->ToJson());
        }
        if (ExecuteTimeValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("executeTime"), ExecuteTimeValue.GetValue());
        }
        if (ChargedValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("charged"), ChargedValue.GetValue());
        }
        if (OutputValue != nullptr && OutputValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *OutputValue)
            {
                v.Add(MakeShared<FJsonValueString>(JsonObjectValue));
            }
            JsonRootObject->SetArrayField(TEXT("output"), v);
        }
        if (MetadataValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("metadata"), MetadataValue->ToJson());
        }
        return JsonRootObject;
    }
}