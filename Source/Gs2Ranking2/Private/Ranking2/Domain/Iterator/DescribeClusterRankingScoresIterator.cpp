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

#include "Ranking2/Domain/Iterator/DescribeClusterRankingScoresIterator.h"
#include "Ranking2/Domain/Model/ClusterRankingScore.h"
#include "Ranking2/Domain/Model/ClusterRankingSeason.h"

#include "Core/Domain/Gs2.h"
#include "Ranking2/Model/Cache/ClusterRankingScore.h"

namespace Gs2::Ranking2::Domain::Iterator
{

    FDescribeClusterRankingScoresIterator::FDescribeClusterRankingScoresIterator(
        const TSharedPtr<Core::Domain::FGs2> Gs2,
        const Gs2::Ranking2::FGs2Ranking2RestClientPtr Client,
        const TOptional<FString> NamespaceName,
        const Gs2::Auth::Model::FAccessTokenPtr AccessToken,
        const TOptional<FString> RankingName,
        const TOptional<FString> ClusterName,
        const TOptional<int64> Season
        // ReSharper disable once CppMemberInitializersOrder
    ):
        Gs2(Gs2),
        Client(Client),
        NamespaceName(NamespaceName),
        AccessToken(AccessToken),
        RankingName(RankingName),
        ClusterName(ClusterName),
        Season(Season)
    {
    }

    FDescribeClusterRankingScoresIterator::FDescribeClusterRankingScoresIterator(
        const FDescribeClusterRankingScoresIterator& From
    ):
        Gs2(From.Gs2),
        Client(From.Client),
        NamespaceName(From.NamespaceName),
        AccessToken(From.AccessToken),
        RankingName(From.RankingName),
        ClusterName(From.ClusterName),
        Season(From.Season)
    {
    }

    Gs2::Core::Model::FGs2ErrorPtr FDescribeClusterRankingScoresIterator::FIteratorNextTask::Action(TSharedPtr<TSharedPtr<Gs2::Ranking2::Model::FClusterRankingScore>> Result)
    {
        ++Iterator;
        *Result = Iterator->Current();
        return Iterator.Error();
    }

    FDescribeClusterRankingScoresIterator::FIterator::FIterator(
        const TSharedRef<FDescribeClusterRankingScoresIterator> Iterable,
        FOneBeforeBegin
    ) :
        Self(Iterable),
        bLast(false),
        bEnd(false),
        PageToken(TOptional<FString>()),
        FetchSize(TOptional<int32>())
    {
    }

    FDescribeClusterRankingScoresIterator::FIterator& FDescribeClusterRankingScoresIterator::FIterator::operator++()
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
            const auto bUseCache = Self->Season.IsSet();
            const auto ListParentKey = Gs2::Ranking2::Model::Cache::FClusterRankingScoreCache::CreateCacheParentKey(
                Self->NamespaceName,
                Self->AccessToken.IsValid() ? Self->AccessToken->GetUserId() : TOptional<FString>(),
                Self->RankingName,
                Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>()
            );

            if (!RangeIteratorOpt && bUseCache)
            {
                Self->Gs2->Cache->MarkListCachedIfUserDataLoaded(
                    Gs2::Ranking2::Model::FClusterRankingScore::TypeName,
                    ListParentKey,
                    Self->AccessToken.IsValid() ? Self->AccessToken->GetUserId() : TOptional<FString>(),
                    Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>()
                );
                Range = Self->Gs2->Cache->TryGetList<Gs2::Ranking2::Model::FClusterRankingScore>(ListParentKey);

                if (Range)
                {
                    Range->RemoveAll([this](const Gs2::Ranking2::Model::FClusterRankingScorePtr& Item) { return Self->ClusterName.IsSet() && Item->GetClusterName() != Self->Gs2->RestSession->NormalizeGrn(Self->ClusterName); });
                    Range->RemoveAll([this](const Gs2::Ranking2::Model::FClusterRankingScorePtr& Item) { return Self->Season && Item->GetSeason() != Self->Season; });
                    bLast = true;
                    RangeIteratorOpt = Range->CreateIterator();
                    PageToken = TOptional<FString>();
                    bEnd = !static_cast<bool>(*RangeIteratorOpt) && bLast;
                    return *this;
                }
            }

            const auto Future = Self->Client->DescribeClusterRankingScores(
                MakeShared<Gs2::Ranking2::Request::FDescribeClusterRankingScoresRequest>()
                    ->WithContextStack(Self->Gs2->DefaultContextStack)
                    ->WithNamespaceName(Self->NamespaceName)
                    ->WithAccessToken(Self->AccessToken == nullptr ? TOptional<FString>() : Self->AccessToken->GetToken())
                    ->WithRankingName(Self->RankingName)
                    ->WithPageToken(PageToken)
                    ->WithLimit(FetchSize)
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
            Range = R->GetItems().IsValid() ? R->GetItems() : MakeShared<TArray<Gs2::Ranking2::Model::FClusterRankingScorePtr>>();
            const auto CacheOwnerSnapshotTimeOffset = Self->AccessToken.IsValid() ? Self->AccessToken->GetTimeOffset() : TOptional<int32>();
            const auto ResultModel = R;


            if (Range.IsValid())
            {
                if (bUseCache)
                {
                    for (const auto& Item : *Range)
                {
                    Self->Gs2->Cache->Put(
                        Gs2::Ranking2::Model::FClusterRankingScore::TypeName,
                        ListParentKey,
                        Gs2::Ranking2::Domain::Model::FClusterRankingScoreDomain::CreateCacheKey(
                            Item->GetClusterName(),
                            Item->GetSeason(),
                            Item->GetUserId()
                        ),
                        Item,
                        FDateTime::Now() + FTimespan::FromMinutes(Gs2::Core::Domain::DefaultCacheMinutes)
                    );
                }
                }
            }
            if (Range)
            {
                Range->RemoveAll([this](const Gs2::Ranking2::Model::FClusterRankingScorePtr& Item) { return Self->ClusterName.IsSet() && Item->GetClusterName() != Self->Gs2->RestSession->NormalizeGrn(Self->ClusterName); });
                Range->RemoveAll([this](const Gs2::Ranking2::Model::FClusterRankingScorePtr& Item) { return Self->Season && Item->GetSeason() != Self->Season; });
            }
            RangeIteratorOpt = Range->CreateIterator();
            PageToken = R->GetNextPageToken();
            bLast = !PageToken.IsSet();
            if (bUseCache && bLast) {
                Self->Gs2->Cache->SetListCached(
                    Gs2::Ranking2::Model::FClusterRankingScore::TypeName,
                    ListParentKey
                );
            }
        }

        bEnd = bLast && !*RangeIteratorOpt;
        return *this;
    }

    FDescribeClusterRankingScoresIterator::FIterator FDescribeClusterRankingScoresIterator::OneBeforeBegin()
    {
        return FIterator::OneBeforeBeginOf(this->AsShared());
    }

    FDescribeClusterRankingScoresIterator::FIterator FDescribeClusterRankingScoresIterator::begin()
    {
        return FIterator::BeginOf(this->AsShared());
    }

    FDescribeClusterRankingScoresIterator::FIterator FDescribeClusterRankingScoresIterator::end()
    {
        return FIterator::EndOf(this->AsShared());
    }
}

#if defined(_MSC_VER)
#pragma warning (pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif

