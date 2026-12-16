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

#include "Ranking/Domain/Iterator/DescribeNearRankingsIterator.h"
#include "Ranking/Domain/Model/Ranking.h"
#include "Ranking/Domain/Model/RankingCategory.h"

#include "Core/Domain/Gs2.h"
#include "Ranking/Model/Cache/Ranking.h"

namespace Gs2::Ranking::Domain::Iterator
{

    FDescribeNearRankingsIterator::FDescribeNearRankingsIterator(
        const TSharedPtr<Core::Domain::FGs2> Gs2,
        const Gs2::Ranking::FGs2RankingRestClientPtr Client,
        const TOptional<FString> NamespaceName,
        const TOptional<FString> CategoryName,
        const TOptional<int64> Score,
        const TOptional<FString> AdditionalScopeName
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Client(Client),
        NamespaceName(NamespaceName),
        CategoryName(CategoryName),
        AdditionalScopeName(AdditionalScopeName),
        Score(Score)
    {
    }

    FDescribeNearRankingsIterator::FDescribeNearRankingsIterator(
        const FDescribeNearRankingsIterator& From
    ):
        Gs2(From.Gs2),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        CategoryName(From.CategoryName),
        AdditionalScopeName(From.AdditionalScopeName),
        Score(From.Score)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FDescribeNearRankingsIterator::FIteratorNextTask::Action(TSharedPtr<TSharedPtr<Gs2::Ranking::Model::FRanking>> Result)
    {
        ++Iterator;
        *Result = Iterator->Current();
        return Iterator.Error();
    }

    FDescribeNearRankingsIterator::FIterator::FIterator(
        const TSharedRef<FDescribeNearRankingsIterator> Iterable,
        FOneBeforeBegin
    ) :
        Self(Iterable),
        bLast(false),
        bEnd(false),
        FetchSize(TOptional<int32>())
    {
    }

    FDescribeNearRankingsIterator::FIterator& FDescribeNearRankingsIterator::FIterator::operator++()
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
            const auto ListParentKey = Gs2::Ranking::Model::Cache::FRankingCache::CreateCacheParentKey(
                Self->NamespaceName,
                TOptional<FString>(),
                Self->CategoryName.IsSet() ? TOptional<FString>(*Self->CategoryName + ":NearRanking") : TOptional<FString>(),
                Self->AdditionalScopeName,
                TOptional<int32>()
            );

            if (!RangeIteratorOpt)
            {
                Range = Self->Gs2->Cache->TryGetList<Gs2::Ranking::Model::FRanking>(ListParentKey);

                if (Range)
                {
                    Range->RemoveAll([this](const Gs2::Ranking::Model::FRankingPtr& Item) { return Self->Score && Item->GetScore() != Self->Score; });
                    bLast = true;
                    RangeIteratorOpt = Range->CreateIterator();
                    bEnd = !static_cast<bool>(*RangeIteratorOpt) && bLast;
                    return *this;
                }
            }

            const auto Future = Self->Client->DescribeNearRankings(
                MakeShared<Gs2::Ranking::Request::FDescribeNearRankingsRequest>()
                    ->WithContextStack(Self->Gs2->DefaultContextStack)
                    ->WithNamespaceName(Self->NamespaceName)
                    ->WithCategoryName(Self->CategoryName)
                    ->WithAdditionalScopeName(Self->AdditionalScopeName)
                    ->WithScore(Self->Score)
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
            for (const auto& Item : *R->GetItems())
            {
                Gs2::Ranking::Model::Cache::FRankingCache::Put(
                    Self->Gs2->Cache,
                    Self->NamespaceName,
                    TOptional<FString>(),
                    Self->CategoryName.IsSet() ? TOptional<FString>(*Self->CategoryName + ":NearRanking") : TOptional<FString>(),
                    Self->AdditionalScopeName,
                    Item->GetUserId(),
                    Item->GetIndex(),
                    TOptional<int32>(),
                    Item
                );
            }
            if (Range)
            {
                Range->RemoveAll([this](const Gs2::Ranking::Model::FRankingPtr& Item) { return Self->Score && Item->GetScore() != Self->Score; });
            }
            RangeIteratorOpt = Range->CreateIterator();
            bLast = true;
            if (bLast) {
                Self->Gs2->Cache->SetListCached(
                    Gs2::Ranking::Model::FRanking::TypeName,
                    ListParentKey
                );
            }
        }

        bEnd = bLast && !*RangeIteratorOpt;
        return *this;
    }

    FDescribeNearRankingsIterator::FIterator FDescribeNearRankingsIterator::OneBeforeBegin()
    {
        return FIterator::OneBeforeBeginOf(this->AsShared());
    }

    FDescribeNearRankingsIterator::FIterator FDescribeNearRankingsIterator::begin()
    {
        return FIterator::BeginOf(this->AsShared());
    }

    FDescribeNearRankingsIterator::FIterator FDescribeNearRankingsIterator::end()
    {
        return FIterator::EndOf(this->AsShared());
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif

