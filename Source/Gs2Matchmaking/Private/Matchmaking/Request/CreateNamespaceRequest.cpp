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

#include "Matchmaking/Request/CreateNamespaceRequest.h"

namespace Gs2::Matchmaking::Request
{
    FCreateNamespaceRequest::FCreateNamespaceRequest():
        NameValue(TOptional<FString>()),
        DescriptionValue(TOptional<FString>()),
        TransactionSettingValue(nullptr),
        TransactionSettingV2Value(nullptr),
        EnableRatingValue(TOptional<bool>()),
        EnableDisconnectDetectionValue(TOptional<FString>()),
        DisconnectDetectionTimeoutSecondsValue(TOptional<int32>()),
        CreateGatheringTriggerTypeValue(TOptional<FString>()),
        CreateGatheringTriggerRealtimeNamespaceIdValue(TOptional<FString>()),
        CreateGatheringTriggerScriptIdValue(TOptional<FString>()),
        CompleteMatchmakingTriggerTypeValue(TOptional<FString>()),
        CompleteMatchmakingTriggerRealtimeNamespaceIdValue(TOptional<FString>()),
        CompleteMatchmakingTriggerScriptIdValue(TOptional<FString>()),
        EnableCollaborateSeasonRatingValue(TOptional<FString>()),
        CollaborateSeasonRatingNamespaceIdValue(TOptional<FString>()),
        CollaborateSeasonRatingTtlValue(TOptional<int32>()),
        CollaborateSeasonRatingRestrictPlayersValue(TOptional<FString>()),
        EnableCollaborateChatValue(TOptional<FString>()),
        CollaborateChatNamespaceIdValue(TOptional<FString>()),
        ChangeRatingScriptValue(nullptr),
        JoinNotificationValue(nullptr),
        LeaveNotificationValue(nullptr),
        CompleteNotificationValue(nullptr),
        ChangeRatingNotificationValue(nullptr),
        LogSettingValue(nullptr)
    {
    }

    FCreateNamespaceRequest::FCreateNamespaceRequest(
        const FCreateNamespaceRequest& From
    ):
        NameValue(From.NameValue),
        DescriptionValue(From.DescriptionValue),
        TransactionSettingValue(From.TransactionSettingValue),
        TransactionSettingV2Value(From.TransactionSettingV2Value),
        EnableRatingValue(From.EnableRatingValue),
        EnableDisconnectDetectionValue(From.EnableDisconnectDetectionValue),
        DisconnectDetectionTimeoutSecondsValue(From.DisconnectDetectionTimeoutSecondsValue),
        CreateGatheringTriggerTypeValue(From.CreateGatheringTriggerTypeValue),
        CreateGatheringTriggerRealtimeNamespaceIdValue(From.CreateGatheringTriggerRealtimeNamespaceIdValue),
        CreateGatheringTriggerScriptIdValue(From.CreateGatheringTriggerScriptIdValue),
        CompleteMatchmakingTriggerTypeValue(From.CompleteMatchmakingTriggerTypeValue),
        CompleteMatchmakingTriggerRealtimeNamespaceIdValue(From.CompleteMatchmakingTriggerRealtimeNamespaceIdValue),
        CompleteMatchmakingTriggerScriptIdValue(From.CompleteMatchmakingTriggerScriptIdValue),
        EnableCollaborateSeasonRatingValue(From.EnableCollaborateSeasonRatingValue),
        CollaborateSeasonRatingNamespaceIdValue(From.CollaborateSeasonRatingNamespaceIdValue),
        CollaborateSeasonRatingTtlValue(From.CollaborateSeasonRatingTtlValue),
        CollaborateSeasonRatingRestrictPlayersValue(From.CollaborateSeasonRatingRestrictPlayersValue),
        EnableCollaborateChatValue(From.EnableCollaborateChatValue),
        CollaborateChatNamespaceIdValue(From.CollaborateChatNamespaceIdValue),
        ChangeRatingScriptValue(From.ChangeRatingScriptValue),
        JoinNotificationValue(From.JoinNotificationValue),
        LeaveNotificationValue(From.LeaveNotificationValue),
        CompleteNotificationValue(From.CompleteNotificationValue),
        ChangeRatingNotificationValue(From.ChangeRatingNotificationValue),
        LogSettingValue(From.LogSettingValue)
    {
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithContextStack(
        const TOptional<FString> ContextStack
    )
    {
        this->ContextStackValue = ContextStack;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithName(
        const TOptional<FString> Name
    )
    {
        this->NameValue = Name;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithDescription(
        const TOptional<FString> Description
    )
    {
        this->DescriptionValue = Description;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithTransactionSetting(
        const TSharedPtr<Model::FTransactionSetting> TransactionSetting
    )
    {
        this->TransactionSettingValue = TransactionSetting;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithTransactionSettingV2(
        const TSharedPtr<Model::FTransactionSettingV2> TransactionSettingV2
    )
    {
        this->TransactionSettingV2Value = TransactionSettingV2;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithEnableRating(
        const TOptional<bool> EnableRating
    )
    {
        this->EnableRatingValue = EnableRating;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithEnableDisconnectDetection(
        const TOptional<FString> EnableDisconnectDetection
    )
    {
        this->EnableDisconnectDetectionValue = EnableDisconnectDetection;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithDisconnectDetectionTimeoutSeconds(
        const TOptional<int32> DisconnectDetectionTimeoutSeconds
    )
    {
        this->DisconnectDetectionTimeoutSecondsValue = DisconnectDetectionTimeoutSeconds;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCreateGatheringTriggerType(
        const TOptional<FString> CreateGatheringTriggerType
    )
    {
        this->CreateGatheringTriggerTypeValue = CreateGatheringTriggerType;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCreateGatheringTriggerRealtimeNamespaceId(
        const TOptional<FString> CreateGatheringTriggerRealtimeNamespaceId
    )
    {
        this->CreateGatheringTriggerRealtimeNamespaceIdValue = CreateGatheringTriggerRealtimeNamespaceId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCreateGatheringTriggerScriptId(
        const TOptional<FString> CreateGatheringTriggerScriptId
    )
    {
        this->CreateGatheringTriggerScriptIdValue = CreateGatheringTriggerScriptId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCompleteMatchmakingTriggerType(
        const TOptional<FString> CompleteMatchmakingTriggerType
    )
    {
        this->CompleteMatchmakingTriggerTypeValue = CompleteMatchmakingTriggerType;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCompleteMatchmakingTriggerRealtimeNamespaceId(
        const TOptional<FString> CompleteMatchmakingTriggerRealtimeNamespaceId
    )
    {
        this->CompleteMatchmakingTriggerRealtimeNamespaceIdValue = CompleteMatchmakingTriggerRealtimeNamespaceId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCompleteMatchmakingTriggerScriptId(
        const TOptional<FString> CompleteMatchmakingTriggerScriptId
    )
    {
        this->CompleteMatchmakingTriggerScriptIdValue = CompleteMatchmakingTriggerScriptId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithEnableCollaborateSeasonRating(
        const TOptional<FString> EnableCollaborateSeasonRating
    )
    {
        this->EnableCollaborateSeasonRatingValue = EnableCollaborateSeasonRating;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCollaborateSeasonRatingNamespaceId(
        const TOptional<FString> CollaborateSeasonRatingNamespaceId
    )
    {
        this->CollaborateSeasonRatingNamespaceIdValue = CollaborateSeasonRatingNamespaceId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCollaborateSeasonRatingTtl(
        const TOptional<int32> CollaborateSeasonRatingTtl
    )
    {
        this->CollaborateSeasonRatingTtlValue = CollaborateSeasonRatingTtl;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCollaborateSeasonRatingRestrictPlayers(
        const TOptional<FString> CollaborateSeasonRatingRestrictPlayers
    )
    {
        this->CollaborateSeasonRatingRestrictPlayersValue = CollaborateSeasonRatingRestrictPlayers;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithEnableCollaborateChat(
        const TOptional<FString> EnableCollaborateChat
    )
    {
        this->EnableCollaborateChatValue = EnableCollaborateChat;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCollaborateChatNamespaceId(
        const TOptional<FString> CollaborateChatNamespaceId
    )
    {
        this->CollaborateChatNamespaceIdValue = CollaborateChatNamespaceId;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithChangeRatingScript(
        const TSharedPtr<Model::FScriptSetting> ChangeRatingScript
    )
    {
        this->ChangeRatingScriptValue = ChangeRatingScript;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithJoinNotification(
        const TSharedPtr<Model::FNotificationSetting> JoinNotification
    )
    {
        this->JoinNotificationValue = JoinNotification;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithLeaveNotification(
        const TSharedPtr<Model::FNotificationSetting> LeaveNotification
    )
    {
        this->LeaveNotificationValue = LeaveNotification;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithCompleteNotification(
        const TSharedPtr<Model::FNotificationSetting> CompleteNotification
    )
    {
        this->CompleteNotificationValue = CompleteNotification;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithChangeRatingNotification(
        const TSharedPtr<Model::FNotificationSetting> ChangeRatingNotification
    )
    {
        this->ChangeRatingNotificationValue = ChangeRatingNotification;
        return SharedThis(this);
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::WithLogSetting(
        const TSharedPtr<Model::FLogSetting> LogSetting
    )
    {
        this->LogSettingValue = LogSetting;
        return SharedThis(this);
    }

    TOptional<FString> FCreateNamespaceRequest::GetContextStack() const
    {
        return ContextStackValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetName() const
    {
        return NameValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetDescription() const
    {
        return DescriptionValue;
    }

    TSharedPtr<Model::FTransactionSetting> FCreateNamespaceRequest::GetTransactionSetting() const
    {
        if (!TransactionSettingValue.IsValid())
        {
            return nullptr;
        }
        return TransactionSettingValue;
    }

    TSharedPtr<Model::FTransactionSettingV2> FCreateNamespaceRequest::GetTransactionSettingV2() const
    {
        if (!TransactionSettingV2Value.IsValid())
        {
            return nullptr;
        }
        return TransactionSettingV2Value;
    }

    TOptional<bool> FCreateNamespaceRequest::GetEnableRating() const
    {
        return EnableRatingValue;
    }

    FString FCreateNamespaceRequest::GetEnableRatingString() const
    {
        if (!EnableRatingValue.IsSet())
        {
            return FString("null");
        }
        return FString(EnableRatingValue.GetValue() ? "true" : "false");
    }

    TOptional<FString> FCreateNamespaceRequest::GetEnableDisconnectDetection() const
    {
        return EnableDisconnectDetectionValue;
    }

    TOptional<int32> FCreateNamespaceRequest::GetDisconnectDetectionTimeoutSeconds() const
    {
        return DisconnectDetectionTimeoutSecondsValue;
    }

    FString FCreateNamespaceRequest::GetDisconnectDetectionTimeoutSecondsString() const
    {
        if (!DisconnectDetectionTimeoutSecondsValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), DisconnectDetectionTimeoutSecondsValue.GetValue());
    }

    TOptional<FString> FCreateNamespaceRequest::GetCreateGatheringTriggerType() const
    {
        return CreateGatheringTriggerTypeValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetCreateGatheringTriggerRealtimeNamespaceId() const
    {
        return CreateGatheringTriggerRealtimeNamespaceIdValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetCreateGatheringTriggerScriptId() const
    {
        return CreateGatheringTriggerScriptIdValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetCompleteMatchmakingTriggerType() const
    {
        return CompleteMatchmakingTriggerTypeValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetCompleteMatchmakingTriggerRealtimeNamespaceId() const
    {
        return CompleteMatchmakingTriggerRealtimeNamespaceIdValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetCompleteMatchmakingTriggerScriptId() const
    {
        return CompleteMatchmakingTriggerScriptIdValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetEnableCollaborateSeasonRating() const
    {
        return EnableCollaborateSeasonRatingValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetCollaborateSeasonRatingNamespaceId() const
    {
        return CollaborateSeasonRatingNamespaceIdValue;
    }

    TOptional<int32> FCreateNamespaceRequest::GetCollaborateSeasonRatingTtl() const
    {
        return CollaborateSeasonRatingTtlValue;
    }

    FString FCreateNamespaceRequest::GetCollaborateSeasonRatingTtlString() const
    {
        if (!CollaborateSeasonRatingTtlValue.IsSet())
        {
            return FString("null");
        }
        return FString::Printf(TEXT("%d"), CollaborateSeasonRatingTtlValue.GetValue());
    }

    TOptional<FString> FCreateNamespaceRequest::GetCollaborateSeasonRatingRestrictPlayers() const
    {
        return CollaborateSeasonRatingRestrictPlayersValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetEnableCollaborateChat() const
    {
        return EnableCollaborateChatValue;
    }

    TOptional<FString> FCreateNamespaceRequest::GetCollaborateChatNamespaceId() const
    {
        return CollaborateChatNamespaceIdValue;
    }

    TSharedPtr<Model::FScriptSetting> FCreateNamespaceRequest::GetChangeRatingScript() const
    {
        if (!ChangeRatingScriptValue.IsValid())
        {
            return nullptr;
        }
        return ChangeRatingScriptValue;
    }

    TSharedPtr<Model::FNotificationSetting> FCreateNamespaceRequest::GetJoinNotification() const
    {
        if (!JoinNotificationValue.IsValid())
        {
            return nullptr;
        }
        return JoinNotificationValue;
    }

    TSharedPtr<Model::FNotificationSetting> FCreateNamespaceRequest::GetLeaveNotification() const
    {
        if (!LeaveNotificationValue.IsValid())
        {
            return nullptr;
        }
        return LeaveNotificationValue;
    }

    TSharedPtr<Model::FNotificationSetting> FCreateNamespaceRequest::GetCompleteNotification() const
    {
        if (!CompleteNotificationValue.IsValid())
        {
            return nullptr;
        }
        return CompleteNotificationValue;
    }

    TSharedPtr<Model::FNotificationSetting> FCreateNamespaceRequest::GetChangeRatingNotification() const
    {
        if (!ChangeRatingNotificationValue.IsValid())
        {
            return nullptr;
        }
        return ChangeRatingNotificationValue;
    }

    TSharedPtr<Model::FLogSetting> FCreateNamespaceRequest::GetLogSetting() const
    {
        if (!LogSettingValue.IsValid())
        {
            return nullptr;
        }
        return LogSettingValue;
    }

    TSharedPtr<FCreateNamespaceRequest> FCreateNamespaceRequest::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FCreateNamespaceRequest>()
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
          ->WithTransactionSetting(Data->HasField(ANSI_TO_TCHAR("transactionSetting")) ? [Data]() -> Model::FTransactionSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("transactionSetting")))
                  {
                      return nullptr;
                  }
                  return Model::FTransactionSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("transactionSetting")));
              }() : nullptr)
          ->WithTransactionSettingV2(Data->HasField(ANSI_TO_TCHAR("transactionSettingV2")) ? [Data]() -> Model::FTransactionSettingV2Ptr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("transactionSettingV2")))
                  {
                      return nullptr;
                  }
                  return Model::FTransactionSettingV2::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("transactionSettingV2")));
              }() : nullptr)
            ->WithEnableRating(Data->HasField(ANSI_TO_TCHAR("enableRating")) ? [Data]() -> TOptional<bool>
              {
                  bool v;
                    if (Data->TryGetBoolField(ANSI_TO_TCHAR("enableRating"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<bool>();
              }() : TOptional<bool>())
            ->WithEnableDisconnectDetection(Data->HasField(ANSI_TO_TCHAR("enableDisconnectDetection")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("enableDisconnectDetection"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithDisconnectDetectionTimeoutSeconds(Data->HasField(ANSI_TO_TCHAR("disconnectDetectionTimeoutSeconds")) ? [Data]() -> TOptional<int32>
              {
                  int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("disconnectDetectionTimeoutSeconds"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int32>();
              }() : TOptional<int32>())
            ->WithCreateGatheringTriggerType(Data->HasField(ANSI_TO_TCHAR("createGatheringTriggerType")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("createGatheringTriggerType"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithCreateGatheringTriggerRealtimeNamespaceId(Data->HasField(ANSI_TO_TCHAR("createGatheringTriggerRealtimeNamespaceId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("createGatheringTriggerRealtimeNamespaceId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithCreateGatheringTriggerScriptId(Data->HasField(ANSI_TO_TCHAR("createGatheringTriggerScriptId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("createGatheringTriggerScriptId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithCompleteMatchmakingTriggerType(Data->HasField(ANSI_TO_TCHAR("completeMatchmakingTriggerType")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("completeMatchmakingTriggerType"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithCompleteMatchmakingTriggerRealtimeNamespaceId(Data->HasField(ANSI_TO_TCHAR("completeMatchmakingTriggerRealtimeNamespaceId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("completeMatchmakingTriggerRealtimeNamespaceId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithCompleteMatchmakingTriggerScriptId(Data->HasField(ANSI_TO_TCHAR("completeMatchmakingTriggerScriptId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("completeMatchmakingTriggerScriptId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithEnableCollaborateSeasonRating(Data->HasField(ANSI_TO_TCHAR("enableCollaborateSeasonRating")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("enableCollaborateSeasonRating"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithCollaborateSeasonRatingNamespaceId(Data->HasField(ANSI_TO_TCHAR("collaborateSeasonRatingNamespaceId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("collaborateSeasonRatingNamespaceId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithCollaborateSeasonRatingTtl(Data->HasField(ANSI_TO_TCHAR("collaborateSeasonRatingTtl")) ? [Data]() -> TOptional<int32>
              {
                  int32 v;
                    if (Data->TryGetNumberField(ANSI_TO_TCHAR("collaborateSeasonRatingTtl"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<int32>();
              }() : TOptional<int32>())
            ->WithCollaborateSeasonRatingRestrictPlayers(Data->HasField(ANSI_TO_TCHAR("collaborateSeasonRatingRestrictPlayers")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("collaborateSeasonRatingRestrictPlayers"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithEnableCollaborateChat(Data->HasField(ANSI_TO_TCHAR("enableCollaborateChat")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("enableCollaborateChat"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
            ->WithCollaborateChatNamespaceId(Data->HasField(ANSI_TO_TCHAR("collaborateChatNamespaceId")) ? [Data]() -> TOptional<FString>
              {
                  FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("collaborateChatNamespaceId"), v))
                  {
                        return TOptional(v);
                  }
                  return TOptional<FString>();
              }() : TOptional<FString>())
          ->WithChangeRatingScript(Data->HasField(ANSI_TO_TCHAR("changeRatingScript")) ? [Data]() -> Model::FScriptSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("changeRatingScript")))
                  {
                      return nullptr;
                  }
                  return Model::FScriptSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("changeRatingScript")));
              }() : nullptr)
          ->WithJoinNotification(Data->HasField(ANSI_TO_TCHAR("joinNotification")) ? [Data]() -> Model::FNotificationSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("joinNotification")))
                  {
                      return nullptr;
                  }
                  return Model::FNotificationSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("joinNotification")));
              }() : nullptr)
          ->WithLeaveNotification(Data->HasField(ANSI_TO_TCHAR("leaveNotification")) ? [Data]() -> Model::FNotificationSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("leaveNotification")))
                  {
                      return nullptr;
                  }
                  return Model::FNotificationSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("leaveNotification")));
              }() : nullptr)
          ->WithCompleteNotification(Data->HasField(ANSI_TO_TCHAR("completeNotification")) ? [Data]() -> Model::FNotificationSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("completeNotification")))
                  {
                      return nullptr;
                  }
                  return Model::FNotificationSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("completeNotification")));
              }() : nullptr)
          ->WithChangeRatingNotification(Data->HasField(ANSI_TO_TCHAR("changeRatingNotification")) ? [Data]() -> Model::FNotificationSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("changeRatingNotification")))
                  {
                      return nullptr;
                  }
                  return Model::FNotificationSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("changeRatingNotification")));
              }() : nullptr)
          ->WithLogSetting(Data->HasField(ANSI_TO_TCHAR("logSetting")) ? [Data]() -> Model::FLogSettingPtr
              {
                  if (Data->HasTypedField<EJson::Null>(ANSI_TO_TCHAR("logSetting")))
                  {
                      return nullptr;
                  }
                  return Model::FLogSetting::FromJson(Data->GetObjectField(ANSI_TO_TCHAR("logSetting")));
              }() : nullptr);
    }

    TSharedPtr<FJsonObject> FCreateNamespaceRequest::ToJson() const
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
        if (TransactionSettingValue != nullptr && TransactionSettingValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("transactionSetting"), TransactionSettingValue->ToJson());
        }
        if (TransactionSettingV2Value != nullptr && TransactionSettingV2Value.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("transactionSettingV2"), TransactionSettingV2Value->ToJson());
        }
        if (EnableRatingValue.IsSet())
        {
            JsonRootObject->SetBoolField(TEXT("enableRating"), EnableRatingValue.GetValue());
        }
        if (EnableDisconnectDetectionValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("enableDisconnectDetection"), EnableDisconnectDetectionValue.GetValue());
        }
        if (DisconnectDetectionTimeoutSecondsValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("disconnectDetectionTimeoutSeconds"), DisconnectDetectionTimeoutSecondsValue.GetValue());
        }
        if (CreateGatheringTriggerTypeValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("createGatheringTriggerType"), CreateGatheringTriggerTypeValue.GetValue());
        }
        if (CreateGatheringTriggerRealtimeNamespaceIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("createGatheringTriggerRealtimeNamespaceId"), CreateGatheringTriggerRealtimeNamespaceIdValue.GetValue());
        }
        if (CreateGatheringTriggerScriptIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("createGatheringTriggerScriptId"), CreateGatheringTriggerScriptIdValue.GetValue());
        }
        if (CompleteMatchmakingTriggerTypeValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("completeMatchmakingTriggerType"), CompleteMatchmakingTriggerTypeValue.GetValue());
        }
        if (CompleteMatchmakingTriggerRealtimeNamespaceIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("completeMatchmakingTriggerRealtimeNamespaceId"), CompleteMatchmakingTriggerRealtimeNamespaceIdValue.GetValue());
        }
        if (CompleteMatchmakingTriggerScriptIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("completeMatchmakingTriggerScriptId"), CompleteMatchmakingTriggerScriptIdValue.GetValue());
        }
        if (EnableCollaborateSeasonRatingValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("enableCollaborateSeasonRating"), EnableCollaborateSeasonRatingValue.GetValue());
        }
        if (CollaborateSeasonRatingNamespaceIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("collaborateSeasonRatingNamespaceId"), CollaborateSeasonRatingNamespaceIdValue.GetValue());
        }
        if (CollaborateSeasonRatingTtlValue.IsSet())
        {
            JsonRootObject->SetNumberField(TEXT("collaborateSeasonRatingTtl"), CollaborateSeasonRatingTtlValue.GetValue());
        }
        if (CollaborateSeasonRatingRestrictPlayersValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("collaborateSeasonRatingRestrictPlayers"), CollaborateSeasonRatingRestrictPlayersValue.GetValue());
        }
        if (EnableCollaborateChatValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("enableCollaborateChat"), EnableCollaborateChatValue.GetValue());
        }
        if (CollaborateChatNamespaceIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("collaborateChatNamespaceId"), CollaborateChatNamespaceIdValue.GetValue());
        }
        if (ChangeRatingScriptValue != nullptr && ChangeRatingScriptValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("changeRatingScript"), ChangeRatingScriptValue->ToJson());
        }
        if (JoinNotificationValue != nullptr && JoinNotificationValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("joinNotification"), JoinNotificationValue->ToJson());
        }
        if (LeaveNotificationValue != nullptr && LeaveNotificationValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("leaveNotification"), LeaveNotificationValue->ToJson());
        }
        if (CompleteNotificationValue != nullptr && CompleteNotificationValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("completeNotification"), CompleteNotificationValue->ToJson());
        }
        if (ChangeRatingNotificationValue != nullptr && ChangeRatingNotificationValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("changeRatingNotification"), ChangeRatingNotificationValue->ToJson());
        }
        if (LogSettingValue != nullptr && LogSettingValue.IsValid())
        {
            JsonRootObject->SetObjectField(TEXT("logSetting"), LogSettingValue->ToJson());
        }
        return JsonRootObject;
    }
}