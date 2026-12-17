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

#include "CoreMinimal.h"
#include "Dom/JsonValue.h"
#include "Async/AsyncWork.h"
#include "Core/Model/ResultMetadata.h"

typedef FString FGs2ErrorType;
typedef FString FGs2ErrorComponent;
typedef FString FGs2ErrorMessage;
typedef FString FGs2ErrorCode;

namespace Gs2::Core::Model
{
    class GS2CORE_API FGs2ErrorDetail
    {
        const FGs2ErrorComponent ComponentValue;
        const FGs2ErrorMessage MessageValue;
        const FGs2ErrorCode CodeValue;

    public:
        FGs2ErrorDetail(
            const FGs2ErrorComponent ComponentValue,
            const FGs2ErrorMessage MessageValue,
            const FGs2ErrorCode CodeValue
        );
        FGs2ErrorDetail(
            const FGs2ErrorDetail& From
        );
        
        ~FGs2ErrorDetail() = default;

        FGs2ErrorComponent Component() const;
        FGs2ErrorMessage Message() const;
        FGs2ErrorCode Code() const;

        FGs2ErrorComponent GetComponent() const;
        FGs2ErrorMessage GetMessage() const;
        FGs2ErrorCode GetCode() const;

        static TSharedPtr<FGs2ErrorDetail> FromJson(TSharedPtr<FJsonValue> Object);
        FString String() const;
    };
    typedef TSharedPtr<FGs2ErrorDetail, ESPMode::ThreadSafe> FGs2ErrorDetailPtr;
    
    class GS2CORE_API FGs2Error
    {
        TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details;
        FResultMetadataPtr Metadata;
        // 失敗の本文の最上位にある result（JSON）。検証 API は失敗しても検証した時点の状態をここに入れて返す
        TOptional<FString> Result;
    public:
        inline static const FGs2ErrorType TypeString = "FGs2Error";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FGs2Error(
            const TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details,
            const FResultMetadataPtr InMetadata = nullptr
        );
        FGs2Error(
            const FGs2Error& From
        );
        virtual ~FGs2Error() = default;

        int32 Count() const
        {
            return this->Details->Num();
        }
        
        TSharedPtr<FGs2ErrorDetail> Detail(const int32 Index) const
        {
            return (*this->Details)[Index];
        }

        TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> GetErrors() const
        {
            return this->Details;
        }

        void SetMetadata(const FResultMetadataPtr InMetadata)
        {
            this->Metadata = InMetadata;
        }

        FResultMetadataPtr GetMetadata() const
        {
            return this->Metadata;
        }

        void SetResult(const TOptional<FString> InResult)
        {
            this->Result = InResult;
        }

        TOptional<FString> GetResult() const
        {
            return this->Result;
        }

        // トランザクションの失敗（{"errors":…,"result":…}）と REST の失敗（{"message":…,"result":…}）のどちらも最上位に result を持つ
        static TOptional<FString> ExtractResult(const TSharedPtr<FJsonObject>& Body);
        
        virtual FGs2ErrorType Type() const = 0;
        virtual FGs2ErrorType SuperType() const = 0;
        bool IsChildOf( const FGs2ErrorType& BaseClass ) const;
        
        static TSharedPtr<FGs2Error> FromResponse(int32 StatusCode, FString Response);
        static TSharedPtr<FGs2Error> FromJson(int32 StatusCode, TArray<TSharedPtr<FJsonValue>> Objects, const FResultMetadataPtr InMetadata = nullptr);
        FString String() const;
    };
    typedef TSharedPtr<FGs2Error, ESPMode::ThreadSafe> FGs2ErrorPtr;

    class GS2CORE_API FBadGatewayError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FBadGatewayError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FBadGatewayError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FBadGatewayError(
            const FBadGatewayError& From
        ): FGs2Error(From) {}
        virtual ~FBadGatewayError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }
        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FBadRequestError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FBadRequestError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FBadRequestError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FBadRequestError(
            const FBadRequestError& From
        ): FGs2Error(From) {}
        virtual ~FBadRequestError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }
        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FConflictError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FConflictError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FConflictError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FConflictError(
            const FConflictError& From
        ): FGs2Error(From) {}
        virtual ~FConflictError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    // The client version is too old (status 426), when the project enforces GS2-Version's version check on all
    // APIs. The reason in the error details: "required" means the version check must be run again (no valid proof,
    // for example after it expired); "outdated" means the app must be updated. Retrying does not help.
    class GS2CORE_API FUpgradeRequiredError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FUpgradeRequiredError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FUpgradeRequiredError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FUpgradeRequiredError(
            const FUpgradeRequiredError& From
        ): FGs2Error(From) {}
        virtual ~FUpgradeRequiredError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    // A request stopped by a GS2-Version maintenance (status 426 whose detail is "version.maintenance.<name>.error.maintenance").
    // It is an FUpgradeRequiredError (IsChildOf), so code that handles that keeps working: go back to the title and run
    // the version check again, whose result carries the running maintenances. Retrying does not help.
    class GS2CORE_API FMaintenanceError : public FUpgradeRequiredError
    {
    public:
        inline static const FGs2ErrorType TypeString = "FMaintenanceError";
        inline static const FGs2ErrorType Class = TypeString;

        explicit FMaintenanceError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FUpgradeRequiredError(Details) {}
        FMaintenanceError(
            const FMaintenanceError& From
        ): FUpgradeRequiredError(From) {}
        virtual ~FMaintenanceError() override = default;

        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return FUpgradeRequiredError::SuperType() + ":" + TypeString;
        }

        // Whether the 426 details are a GS2-Version maintenance.
        static bool IsMaintenance(const TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>>& Details)
        {
            if (!Details.IsValid())
            {
                return false;
            }
            for (const auto& Detail : *Details)
            {
                if (Detail.IsValid() && Detail->Message().StartsWith(TEXT("version.maintenance.")))
                {
                    return true;
                }
            }
            return false;
        }
    };

    class GS2CORE_API FInternalServerError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FInternalServerError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FInternalServerError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FInternalServerError(
            const FInternalServerError& From
        ): FGs2Error(From) {}
        virtual ~FInternalServerError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FNotFoundError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FNotFoundError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FNotFoundError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FNotFoundError(
            const FNotFoundError& From
        ): FGs2Error(From) {}
        virtual ~FNotFoundError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FQuotaLimitExceedError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FQuotaLimitExceedError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FQuotaLimitExceedError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FQuotaLimitExceedError(
            const FQuotaLimitExceedError& From
        ): FGs2Error(From) {}
        virtual ~FQuotaLimitExceedError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FServiceUnavailableError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FServiceUnavailableError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FServiceUnavailableError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FServiceUnavailableError(
            const FServiceUnavailableError& From
        ): FGs2Error(From) {}
        virtual ~FServiceUnavailableError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FRequestTimeoutError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FRequestTimeoutError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FRequestTimeoutError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FRequestTimeoutError(
            const FRequestTimeoutError& From
        ): FGs2Error(From) {}
        virtual ~FRequestTimeoutError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FUnauthorizedError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FUnauthorizedError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FUnauthorizedError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FUnauthorizedError(
            const FUnauthorizedError& From
        ): FGs2Error(From) {}
        virtual ~FUnauthorizedError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FUnknownError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FUnknownError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FUnknownError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FUnknownError(
            const FUnknownError& From
        ): FGs2Error(From) {}
        virtual ~FUnknownError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };

    class GS2CORE_API FNoInternetConnectionError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FNoInternetConnectionError";
        inline static const FGs2ErrorType Class = TypeString;

        explicit FNoInternetConnectionError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FNoInternetConnectionError(
            const FNoInternetConnectionError& From
        ): FGs2Error(From) {}
        virtual ~FNoInternetConnectionError() override = default;

        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FSessionNotOpenError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FSessionNotOpenError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FSessionNotOpenError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FSessionNotOpenError(
            const FSessionNotOpenError& From
        ): FGs2Error(From) {}
        virtual ~FSessionNotOpenError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    class GS2CORE_API FNotExecutedError : public FGs2Error
    {
    public:
        inline static const FGs2ErrorType TypeString = "FNotExecutedError";
        inline static const FGs2ErrorType Class = TypeString;
        
        explicit FNotExecutedError(TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details): FGs2Error(Details) {}
        FNotExecutedError(
            const FNotExecutedError& From
        ): FGs2Error(From) {}
        virtual ~FNotExecutedError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }
    };
    
    template<class TTask>
    class FTransactionError final : public FGs2Error
    {
        TFunction<TSharedPtr<FAsyncTask<TTask>> ()> RetryFunction;
    public:
        inline static const FGs2ErrorType TypeString = "FTransactionError";
        inline static const FGs2ErrorType Class = TypeString;
        
        FTransactionError(
            const TSharedPtr<TArray<TSharedPtr<FGs2ErrorDetail>>> Details,
            const TFunction<TSharedPtr<FAsyncTask<TTask>> ()> Retry
        ): FGs2Error(Details), RetryFunction(Retry) {}
        FTransactionError(
            const FTransactionError& From
        ): FGs2Error(From), RetryFunction(From.RetryFunction) {}
        virtual ~FTransactionError() override = default;
        
        virtual FGs2ErrorType Type() const override
        {
            return TypeString;
        }

        virtual FGs2ErrorType SuperType() const override
        {
            return Core::Model::FGs2Error::TypeString + ":" + TypeString;
        }

        TSharedPtr<FAsyncTask<TTask>> Retry() const
        {
            return RetryFunction();
        }
    };
}
