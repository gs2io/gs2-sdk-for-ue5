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

#include "Ranking2/Result/CreateGlobalRankingReceivedRewardByStampTaskResult.h"

namespace Gs2::Ranking2::Result
{
    FCreateGlobalRankingReceivedRewardByStampTaskResult::FCreateGlobalRankingReceivedRewardByStampTaskResult():
        ItemValue(nullptr),
        NewContextStackValue(TOptional<FString>()),
        MetadataValue(nullptr)
    {
    }

    FCreateGlobalRankingReceivedRewardByStampTaskResult::FCreateGlobalRankingReceivedRewardByStampTaskResult(
        const FCreateGlobalRankingReceivedRewardByStampTaskResult& From
    ):
        ItemValue(From.ItemValue),
        NewContextStackValue(From.NewContextStackValue),
        MetadataValue(From.MetadataValue)
    {
    }

    TSharedPtr<FCreateGlobalRankingReceivedRewardByStampTaskResult> FCreateGlobalRankingReceivedRewardByStampTaskResult::WithItem(
        const TSharedPtr<Model::FGlobalRankingReceivedReward> Item
    )
    {
        this->ItemValue = Item;
        return SharedThis(this);
    }

    TSharedPtr<FCreateGlobalRankingReceivedRewardByStampTaskResult> FCreateGlobalRankingReceivedRewardByStampTaskResult::WithNewContextStack(
        const TOptional<FString> NewContextStack
    )
    {
        this->NewContextStackValue = NewContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FCreateGlobalRankingReceivedRewardByStampTaskResult> FCreateGlobalRankingReceivedRewardByStampTaskResult::WithMetadata(
        const TSharedPtr<Gs2::Core::Model::FResultMetadata> Metadata
    )
    {
        this->MetadataValue = Metadata;
        return SharedThis(this);
    }

    TSharedPtr<Model::FGlobalRankingReceivedReward> FCreateGlobalRankingReceivedRewardByStampTaskResult::GetItem() const
    {
        if (!ItemValue.IsValid())
        {
            return nullptr;
        }
        return ItemValue;
    }

    TOptional<FString> FCreateGlobalRankingReceivedRewardByStampTaskResult::GetNewContextStack() const
    {
        return NewContextStackValue;
    }

    TSharedPtr<Gs2::Core::Model::FResultMetadata> FCreateGlobalRankingReceivedRewardByStampTaskResult::GetMetadata() const
    {
        return MetadataValue;
    }

    TSharedPtr<FCreateGlobalRankingReceivedRewardByStampTaskResult> FCreateGlobalRankingReceivedRewardByStampTaskResult::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCreateGlobalRankingReceivedRewardByStampTaskResult>()
            ->WithItem(Data->HasField(ANSI_TO_TCHAR("item")) ? [Data]() -> Model::FGlobalRankingReceivedRewardPtr
                 {
                    if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("item")))
                    {
                        return nullptr;
                    }
                    return Model::FGlobalRankingReceivedReward::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("item")));
                 }() : nullptr)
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

    TSharedPtr<FJsonObject> FCreateGlobalRankingReceivedRewardByStampTaskResult::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ItemValue != nullptr && ItemValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("item"), ItemValue->ToJson());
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