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

#include "Formation/Action/Gs2FormationActionSetFormWithVerify.h"
#include "Core/BpGs2Constant.h"

UGs2FormationSetFormWithVerifyAsyncFunction::UGs2FormationSetFormWithVerifyAsyncFunction(
    const FObjectInitializer& ObjectInitializer
): Super(ObjectInitializer)
{
    
}

UGs2FormationSetFormWithVerifyAsyncFunction* UGs2FormationSetFormWithVerifyAsyncFunction::SetFormWithVerify(
    UObject* WorldContextObject,
    FGs2FormationOwnForm Form,
    TArray<FGs2FormationSlot> Slots
)
{
    UGs2FormationSetFormWithVerifyAsyncFunction* Action = NewObject<UGs2FormationSetFormWithVerifyAsyncFunction>();
    Action->RegisterWithGameInstance(WorldContextObject);
    if (Form.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2FormationSetFormWithVerifyAsyncFunction::SetFormWithVerify] Form parameter specification is missing."))
        return Action;
    }
    Action->Form = Form;
    Action->Slots = Slots;
    return Action;
}

void UGs2FormationSetFormWithVerifyAsyncFunction::Activate()
{
    if (Form.Value == nullptr) {
        UE_LOG(BpGs2Log, Error, TEXT("[UGs2FormationSetFormWithVerifyAsyncFunction] Form parameter specification is missing."))
        return;
    }

    auto Future = Form.Value->SetFormWithVerify(
        [&]
        {
            TArray<Gs2::UE5::Formation::Model::FEzSlotPtr> r;
            for (auto v : Slots)
            {
                r.Add(FGs2FormationSlotToEzSlot(v));
            }
            return r;
        }()
    );
    Future->GetTask().OnSuccessDelegate().BindLambda([&](auto Result)
    {
        FGs2FormationOwnForm ReturnForm;
        ReturnForm.Value = Result;
        const FGs2Error ReturnError;
        OnSuccess.Broadcast(ReturnForm, ReturnError);
        SetReadyToDestroy();
    });
    Future->GetTask().OnErrorDelegate().BindLambda([&](auto Error)
    {
        FGs2FormationOwnForm ReturnForm;
        FGs2Error ReturnError;
        ReturnError.Value = Error;
        OnError.Broadcast(ReturnForm, ReturnError);
        SetReadyToDestroy();
    });
    Future->StartBackgroundTask();
}