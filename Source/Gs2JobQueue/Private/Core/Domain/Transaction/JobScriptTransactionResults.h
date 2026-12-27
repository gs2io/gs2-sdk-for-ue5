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

#pragma once

#include "Core/Domain/Gs2.h"
#include "Core/Model/ResultMetadata.h"

namespace Gs2::Core::Domain
{
	// ジョブが呼んだ API の応答は、metadata も含めてジョブの結果の本文に入る。その中のスクリプトの取引の結果は
	// ほかのどこにも返らないので、API の応答を直接受け取ったときと同じ処理でキャッシュに反映する。
	// 反映済みのとき（bSkipCallback）は、失敗した取引のエラーだけを返す
	inline Gs2::Core::Model::FGs2ErrorPtr ApplyJobScriptTransactionResults(
		const FGs2Ptr& Gs2,
		const TSharedPtr<FJsonObject>& ResultJson,
		const TOptional<int32>& TimeOffset,
		const bool bSkipCallback
	)
	{
		const TSharedPtr<FJsonObject>* MetadataJson = nullptr;
		if (!ResultJson.IsValid() || !ResultJson->TryGetObjectField(ANSI_TO_TCHAR("metadata"), MetadataJson))
		{
			return nullptr;
		}
		const auto Metadata = Gs2::Core::Model::FResultMetadata::FromJson(*MetadataJson);
		if (!bSkipCallback)
		{
			return Gs2->UpdateCacheFromScriptTransactionResults(Metadata, TimeOffset);
		}
		Model::FTransactionConfiguration ErrorOnly(*Gs2->TransactionConfiguration);
		ErrorOnly.VerifyActionEventHandler = nullptr;
		ErrorOnly.ConsumeActionEventHandler = nullptr;
		ErrorOnly.AcquireActionEventHandler = nullptr;
		return ErrorOnly.ApplyScriptTransactionResults(Gs2->Cache, Metadata, TimeOffset);
	}
}
