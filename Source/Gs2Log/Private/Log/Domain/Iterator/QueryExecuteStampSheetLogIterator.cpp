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
 * 
 * deny overwrite
 */

#if defined(_MSC_VER)
#pragma warning (push)
#pragma warning (disable: 4458) // Declaration hides class member
#elif defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wshadow" // declaration shadows a field of
#endif

// ReSharper disable CppUnusedIncludeDirective

#include "Log/Domain/Iterator/QueryExecuteStampSheetLogIterator.h"
#include "Log/Domain/Model/ExecuteStampSheetLog.h"
#include "Log/Domain/Model/Namespace.h"

#include "Core/Domain/Gs2.h"
#include "Log/Model/Cache/ExecuteStampSheetLog.h"
#include "Log/Model/Cache/Namespace.h"

namespace Gs2::Log::Domain::Iterator
{

    FQueryExecuteStampSheetLogIterator::FQueryExecuteStampSheetLogIterator(
        const TSharedPtr<Core::Domain::FGs2> Gs2,
        const Gs2::Log::FGs2LogRestClientPtr Client,
        const TOptional<FString> NamespaceName,
        const TOptional<FString> Service,
        const TOptional<FString> Method,
        const TOptional<FString> UserId,
        const TOptional<FString> Action,
        const TOptional<int64> Begin,
        const TOptional<int64> End,
        const TOptional<bool> LongTerm,
        const TOptional<FString> TimeOffsetToken
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Client(Client),
        NamespaceName(NamespaceName),
        Service(Service),
        Method(Method),
        UserId(UserId),
        Action(Action),
        Begin(Begin),
        End(End),
        LongTerm(LongTerm),
        TimeOffsetToken(TimeOffsetToken)
    {
    }

    FQueryExecuteStampSheetLogIterator::FQueryExecuteStampSheetLogIterator(
        const FQueryExecuteStampSheetLogIterator& From
    ):
        Gs2(From.Gs2),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        Service(From.Service),
        Method(From.Method),
        UserId(From.UserId),
        Action(From.Action),
        Begin(From.Begin),
        End(From.End),
        LongTerm(From.LongTerm),
        TimeOffsetToken(From.TimeOffsetToken)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FQueryExecuteStampSheetLogIterator::FIteratorNextTask::Action(TSharedPtr<TSharedPtr<Gs2::Log::Model::FExecuteStampSheetLog>> Result)
    {
        ++Iterator;
        *Result = Iterator->Current();
        return Iterator.Error();
    }

    FQueryExecuteStampSheetLogIterator::FIterator::FIterator(
        const TSharedRef<FQueryExecuteStampSheetLogIterator> Iterable,
        FOneBeforeBegin
    ) :
        Self(Iterable),
        bLast(false),
        bEnd(false),
        PageToken(TOptional<FString>()),
        FetchSize(TOptional<int32>())
    {
    }

    FQueryExecuteStampSheetLogIterator::FIterator& FQueryExecuteStampSheetLogIterator::FIterator::operator++()
    {
        

        if (bEnd) return *this;

        if (ErrorValue && bLast)
        {
            bEnd = true;
            return *this;
        }

        if (RangeIteratorOpt) ++*RangeIteratorOpt;

        // 0 件のページ（手元で絞った・サーバーが返した）は読み飛ばす
        while (!RangeIteratorOpt || (!*RangeIteratorOpt && !bLast))
        {
            const auto ListParentKey = Gs2::Log::Model::Cache::FExecuteStampSheetLogCache::CreateCacheParentKey(
                Self->NamespaceName,
                TOptional<int32>()
            );

            if (!RangeIteratorOpt)
            {
                Range = Self->Gs2->Cache->TryGetList<Gs2::Log::Model::FExecuteStampSheetLog>(ListParentKey);

                if (Range)
                {
                    Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->Service && Item->GetService() != Self->Service; });
                    Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->Method && Item->GetMethod() != Self->Method; });
                    Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->UserId && Item->GetUserId() != Self->UserId; });
                    Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->Action && Item->GetAction() != Self->Action; });
                    Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->Begin && *Item->GetTimestamp() < *Self->Begin; });
                    Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->End && *Item->GetTimestamp() > *Self->End; });
                    bLast = true;
                    RangeIteratorOpt = Range->CreateIterator();
                    PageToken = TOptional<FString>();
                    bEnd = !static_cast<bool>(*RangeIteratorOpt) && bLast;
                    return *this;
                }
            }

            const auto Future = Self->Client->QueryExecuteStampSheetLog(
                MakeShared<Gs2::Log::Request::FQueryExecuteStampSheetLogRequest>()
                    ->WithContextStack(Self->Gs2->DefaultContextStack)
                    ->WithNamespaceName(Self->NamespaceName)
                    ->WithService(Self->Service)
                    ->WithMethod(Self->Method)
                    ->WithUserId(Self->UserId)
                    ->WithAction(Self->Action)
                    ->WithBegin(Self->Begin)
                    ->WithEnd(Self->End)
                    ->WithLongTerm(Self->LongTerm)
                    ->WithPageToken(PageToken)
                    ->WithLimit(FetchSize)
                    ->WithTimeOffsetToken(Self->TimeOffsetToken)
            );
            Future->StartSynchronousTask();
            if (Future->GetTask().IsError())
            {
                ErrorValue = Future->GetTask().Error();
                bLast = true;
                return *this;
            }
            else
            {
                ErrorValue = nullptr;
            }
            const auto R = Future->GetTask().Result();
            Future->EnsureCompletion();
            Range = R->GetItems();
            for (auto Item : *R->GetItems())
            {
                Self->Gs2->Cache->Put(
                    Gs2::Log::Model::FExecuteStampSheetLog::TypeName,
                    ListParentKey,
                    Gs2::Log::Domain::Model::FExecuteStampSheetLogDomain::CreateCacheKey(
                    ),
                    Item,
                    FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
                );
            }
            if (Range)
            {
                Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->Service && Item->GetService() != Self->Service; });
                Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->Method && Item->GetMethod() != Self->Method; });
                Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->UserId && Item->GetUserId() != Self->UserId; });
                Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->Action && Item->GetAction() != Self->Action; });
                Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->Begin && *Item->GetTimestamp() < *Self->Begin; });
                Range->RemoveAll([this](const Gs2::Log::Model::FExecuteStampSheetLogPtr& Item) { return Self->End && *Item->GetTimestamp() > *Self->End; });
            }
            RangeIteratorOpt = Range->CreateIterator();
            PageToken = R->GetNextPageToken();
            bLast = !PageToken.IsSet();
            if (bLast) {
                Self->Gs2->Cache->SetListCached(
                    Gs2::Log::Model::FExecuteStampSheetLog::TypeName,
                    ListParentKey
                );
            }
        }

        bEnd = bLast && !*RangeIteratorOpt;
        return *this;
    }

    FQueryExecuteStampSheetLogIterator::FIterator FQueryExecuteStampSheetLogIterator::OneBeforeBegin()
    {
        return FIterator::OneBeforeBeginOf(this->AsShared());
    }

    FQueryExecuteStampSheetLogIterator::FIterator FQueryExecuteStampSheetLogIterator::begin()
    {
        return FIterator::BeginOf(this->AsShared());
    }

    FQueryExecuteStampSheetLogIterator::FIterator FQueryExecuteStampSheetLogIterator::end()
    {
        return FIterator::EndOf(this->AsShared());
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif

