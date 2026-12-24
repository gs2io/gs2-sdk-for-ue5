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

#include "Account/Model/OpenIdConnectSetting.h"

namespace Gs2::Account::Model
{
    FOpenIdConnectSetting::FOpenIdConnectSetting():
        ConfigurationPathValue(TOptional<FString>()),
        ClientIdValue(TOptional<FString>()),
        AllowedClientIdsValue(nullptr),
        ClientSecretValue(TOptional<FString>()),
        AppleTeamIdValue(TOptional<FString>()),
        AppleKeyIdValue(TOptional<FString>()),
        ApplePrivateKeyPemValue(TOptional<FString>()),
        DoneEndpointUrlValue(TOptional<FString>()),
        AdditionalScopeValuesValue(nullptr),
        AdditionalReturnValuesValue(nullptr)
    {
    }

    FOpenIdConnectSetting::FOpenIdConnectSetting(
        const FOpenIdConnectSetting& From
    ):
        ConfigurationPathValue(From.ConfigurationPathValue),
        ClientIdValue(From.ClientIdValue),
        AllowedClientIdsValue(From.AllowedClientIdsValue),
        ClientSecretValue(From.ClientSecretValue),
        AppleTeamIdValue(From.AppleTeamIdValue),
        AppleKeyIdValue(From.AppleKeyIdValue),
        ApplePrivateKeyPemValue(From.ApplePrivateKeyPemValue),
        DoneEndpointUrlValue(From.DoneEndpointUrlValue),
        AdditionalScopeValuesValue(From.AdditionalScopeValuesValue),
        AdditionalReturnValuesValue(From.AdditionalReturnValuesValue)
    {
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithConfigurationPath(
        const TOptional<FString> ConfigurationPath
    )
    {
        this->ConfigurationPathValue = ConfigurationPath;
        return SharedThis(this);
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithClientId(
        const TOptional<FString> ClientId
    )
    {
        this->ClientIdValue = ClientId;
        return SharedThis(this);
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithAllowedClientIds(
        const TSharedPtr<TArray<FString>> AllowedClientIds
    )
    {
        this->AllowedClientIdsValue = AllowedClientIds;
        return SharedThis(this);
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithClientSecret(
        const TOptional<FString> ClientSecret
    )
    {
        this->ClientSecretValue = ClientSecret;
        return SharedThis(this);
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithAppleTeamId(
        const TOptional<FString> AppleTeamId
    )
    {
        this->AppleTeamIdValue = AppleTeamId;
        return SharedThis(this);
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithAppleKeyId(
        const TOptional<FString> AppleKeyId
    )
    {
        this->AppleKeyIdValue = AppleKeyId;
        return SharedThis(this);
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithApplePrivateKeyPem(
        const TOptional<FString> ApplePrivateKeyPem
    )
    {
        this->ApplePrivateKeyPemValue = ApplePrivateKeyPem;
        return SharedThis(this);
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithDoneEndpointUrl(
        const TOptional<FString> DoneEndpointUrl
    )
    {
        this->DoneEndpointUrlValue = DoneEndpointUrl;
        return SharedThis(this);
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithAdditionalScopeValues(
        const TSharedPtr<TArray<TSharedPtr<Model::FScopeValue>>> AdditionalScopeValues
    )
    {
        this->AdditionalScopeValuesValue = AdditionalScopeValues;
        return SharedThis(this);
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::WithAdditionalReturnValues(
        const TSharedPtr<TArray<FString>> AdditionalReturnValues
    )
    {
        this->AdditionalReturnValuesValue = AdditionalReturnValues;
        return SharedThis(this);
    }
    TOptional<FString> FOpenIdConnectSetting::GetConfigurationPath() const
    {
        return ConfigurationPathValue;
    }
    TOptional<FString> FOpenIdConnectSetting::GetClientId() const
    {
        return ClientIdValue;
    }
    TSharedPtr<TArray<FString>> FOpenIdConnectSetting::GetAllowedClientIds() const
    {
        return AllowedClientIdsValue;
    }
    TOptional<FString> FOpenIdConnectSetting::GetClientSecret() const
    {
        return ClientSecretValue;
    }
    TOptional<FString> FOpenIdConnectSetting::GetAppleTeamId() const
    {
        return AppleTeamIdValue;
    }
    TOptional<FString> FOpenIdConnectSetting::GetAppleKeyId() const
    {
        return AppleKeyIdValue;
    }
    TOptional<FString> FOpenIdConnectSetting::GetApplePrivateKeyPem() const
    {
        return ApplePrivateKeyPemValue;
    }
    TOptional<FString> FOpenIdConnectSetting::GetDoneEndpointUrl() const
    {
        return DoneEndpointUrlValue;
    }
    TSharedPtr<TArray<TSharedPtr<Model::FScopeValue>>> FOpenIdConnectSetting::GetAdditionalScopeValues() const
    {
        return AdditionalScopeValuesValue;
    }
    TSharedPtr<TArray<FString>> FOpenIdConnectSetting::GetAdditionalReturnValues() const
    {
        return AdditionalReturnValuesValue;
    }

    TSharedPtr<FOpenIdConnectSetting> FOpenIdConnectSetting::FromJson(const TSharedPtr<FJsonObject> Data)
    {
        if (Data == nullptr) {
            return nullptr;
        }
        return MakeShared<FOpenIdConnectSetting>()
            ->WithConfigurationPath(Data->HasField(ANSI_TO_TCHAR("configurationPath")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("configurationPath"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithClientId(Data->HasField(ANSI_TO_TCHAR("clientId")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("clientId"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithAllowedClientIds(Data->HasField(ANSI_TO_TCHAR("allowedClientIds")) ? [Data]() -> TSharedPtr<TArray<FString>>
                {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("allowedClientIds")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<FString>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("allowedClientIds")))
                    {
                        v->Add(JsonObjectValue->AsString());
                    }
                    return v;
                 }() : nullptr)
            ->WithClientSecret(Data->HasField(ANSI_TO_TCHAR("clientSecret")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("clientSecret"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithAppleTeamId(Data->HasField(ANSI_TO_TCHAR("appleTeamId")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("appleTeamId"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithAppleKeyId(Data->HasField(ANSI_TO_TCHAR("appleKeyId")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("appleKeyId"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithApplePrivateKeyPem(Data->HasField(ANSI_TO_TCHAR("applePrivateKeyPem")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("applePrivateKeyPem"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithDoneEndpointUrl(Data->HasField(ANSI_TO_TCHAR("doneEndpointUrl")) ? [Data]() -> TOptional<FString>
                {
                    FString v("");
                    if (Data->TryGetStringField(ANSI_TO_TCHAR("doneEndpointUrl"), v))
                    {
                        return TOptional(v);
                    }
                    return TOptional<FString>();
                }() : TOptional<FString>())
            ->WithAdditionalScopeValues(Data->HasField(ANSI_TO_TCHAR("additionalScopeValues")) ? [Data]() -> TSharedPtr<TArray<Model::FScopeValuePtr>>
                {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("additionalScopeValues")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<Model::FScopeValuePtr>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("additionalScopeValues")))
                    {
                        v->Add(Model::FScopeValue::FromJson(JsonObjectValue->AsObject()));
                    }
                    return v;
                 }() : nullptr)
            ->WithAdditionalReturnValues(Data->HasField(ANSI_TO_TCHAR("additionalReturnValues")) ? [Data]() -> TSharedPtr<TArray<FString>>
                {
                    if (!Data->HasTypedField<EJson::Array>(ANSI_TO_TCHAR("additionalReturnValues")))
                    {
                        return nullptr;
                    }
                    auto v = MakeShared<TArray<FString>>();
                    for (auto JsonObjectValue : Data->GetArrayField(ANSI_TO_TCHAR("additionalReturnValues")))
                    {
                        v->Add(JsonObjectValue->AsString());
                    }
                    return v;
                 }() : nullptr);
    }

    TSharedPtr<FJsonObject> FOpenIdConnectSetting::ToJson() const
    {
        const TSharedPtr<FJsonObject> JsonRootObject = MakeShared<FJsonObject>();
        if (ConfigurationPathValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("configurationPath"), ConfigurationPathValue.GetValue());
        }
        if (ClientIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("clientId"), ClientIdValue.GetValue());
        }
        if (AllowedClientIdsValue != nullptr && AllowedClientIdsValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *AllowedClientIdsValue)
            {
                v.Add(MakeShared<FJsonValueString>(JsonObjectValue));
            }
            JsonRootObject->SetArrayField(TEXT("allowedClientIds"), v);
        }
        if (ClientSecretValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("clientSecret"), ClientSecretValue.GetValue());
        }
        if (AppleTeamIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("appleTeamId"), AppleTeamIdValue.GetValue());
        }
        if (AppleKeyIdValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("appleKeyId"), AppleKeyIdValue.GetValue());
        }
        if (ApplePrivateKeyPemValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("applePrivateKeyPem"), ApplePrivateKeyPemValue.GetValue());
        }
        if (DoneEndpointUrlValue.IsSet())
        {
            JsonRootObject->SetStringField(TEXT("doneEndpointUrl"), DoneEndpointUrlValue.GetValue());
        }
        if (AdditionalScopeValuesValue != nullptr && AdditionalScopeValuesValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *AdditionalScopeValuesValue)
            {
                v.Add(MakeShared<FJsonValueObject>(JsonObjectValue->ToJson()));
            }
            JsonRootObject->SetArrayField(TEXT("additionalScopeValues"), v);
        }
        if (AdditionalReturnValuesValue != nullptr && AdditionalReturnValuesValue.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> v;
            for (auto JsonObjectValue : *AdditionalReturnValuesValue)
            {
                v.Add(MakeShared<FJsonValueString>(JsonObjectValue));
            }
            JsonRootObject->SetArrayField(TEXT("additionalReturnValues"), v);
        }
        return JsonRootObject;
    }

    FString FOpenIdConnectSetting::TypeName = "OpenIdConnectSetting";
}