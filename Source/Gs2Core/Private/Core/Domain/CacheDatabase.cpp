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


#include "Core/Domain/CacheDatabase.h"

#include "Gs2Constant.h"

#include <atomic>

typedef FString FTypeName;
typedef FString FParentCacheKey;
typedef FString FCacheKey;

namespace Gs2::Core::Domain
{

int32 DefaultCacheMinutes = 60;

FDateTime ToCacheExpiry(const int64 UnixTimeMillis)
{
    const int64 NowUtcMillis = static_cast<int64>(FDateTime::UtcNow().ToUnixTimestampDecimal() * 1000.0);
    return FDateTime::Now() + FTimespan::FromMilliseconds(static_cast<double>(UnixTimeMillis - NowUtcMillis));
}

struct FCacheDatabase::FLockRegistry
{
    struct FLockEntry
    {
        FCriticalSection* Identity = nullptr;
        TWeakPtr<FCriticalSection> Lock;
    };

    FCriticalSection Mutex;
    TMap<FTypeName, TMap<FParentCacheKey, TMap<FCacheKey, FLockEntry>>> Locks;
};

namespace
{
    struct FNotificationBatch;
    thread_local FNotificationBatch* GNotificationBatch = nullptr;

    struct FNotificationBatch
    {
        FCacheDatabase* Cache;
        FNotificationBatch* Parent;
        TArray<TFunction<void()>> Notifications;

        explicit FNotificationBatch(FCacheDatabase* InCache)
            : Cache(InCache), Parent(GNotificationBatch)
        {
            GNotificationBatch = this;
        }

        ~FNotificationBatch()
        {
            GNotificationBatch = Parent;
            for (auto* Batch = Parent; Batch; Batch = Batch->Parent)
            {
                if (Batch->Cache == Cache)
                {
                    Batch->Notifications.Append(MoveTemp(Notifications));
                    return;
                }
            }
            for (auto& Notification : Notifications) Notification();
        }

        FNotificationBatch(const FNotificationBatch&) = delete;
        FNotificationBatch& operator=(const FNotificationBatch&) = delete;
        FNotificationBatch(FNotificationBatch&&) = delete;
        FNotificationBatch& operator=(FNotificationBatch&&) = delete;
    };
}

namespace 
{
    template<class TKey, class TValue>
    TValue& Ensure(TMap<TKey, TValue>&Map, TKey& Key)
    {
        auto* Value = Map.Find(Key);
        if (Value != nullptr) return *Value;
        return Map.Add(Key, TValue());
    }
}

FCacheDatabase::FCacheDatabase()
    : LockRegistry(MakeShared<FLockRegistry>())
{
}

FCacheDatabase::FCacheDatabase(
    const FCacheDatabase& From
)
    : LockRegistry(MakeShared<FLockRegistry>())
{
    FScopeLock Lock(&From.Mutex);
    Cache = From.Cache;
    CacheUpdateCallback = From.CacheUpdateCallback;
    ListCached = From.ListCached;
    ListCacheUpdateCallback = From.ListCacheUpdateCallback;
    ListCacheUpdateRequired = From.ListCacheUpdateRequired;
    ListUpdateContexts = From.ListUpdateContexts;
    ListCachedUntil = From.ListCachedUntil;
    DeletedFromListCache = From.DeletedFromListCache;
    UserDataLoaded = From.UserDataLoaded;
}

TSharedPtr<FCriticalSection> FCacheDatabase::GetLockObject(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    FCacheKey Key
)
{
    const TSharedPtr<FLockRegistry> State = LockRegistry;
    FScopeLock Lock(&State->Mutex);

    auto& Entry = State->Locks.FindOrAdd(Kind).FindOrAdd(ParentKey).FindOrAdd(Key);
    if (auto Existing = Entry.Lock.Pin()) return Existing;

    TSharedPtr<FCriticalSection> Result = MakeShareable(
        new FCriticalSection(),
        [State, Kind, ParentKey, Key](FCriticalSection* LockObject)
        {
            {
                FScopeLock StateLock(&State->Mutex);
                auto* KindEntries = State->Locks.Find(Kind);
                if (KindEntries)
                {
                    auto* ParentEntries = KindEntries->Find(ParentKey);
                    if (ParentEntries)
                    {
                        auto* LockEntry = ParentEntries->Find(Key);
                        if (LockEntry && LockEntry->Identity == LockObject)
                        {
                            ParentEntries->Remove(Key);
                            if (ParentEntries->Num() == 0)
                            {
                                KindEntries->Remove(ParentKey);
                                if (KindEntries->Num() == 0) State->Locks.Remove(Kind);
                            }
                        }
                    }
                }
            }
            delete LockObject;
        }
    );
    Entry.Identity = Result.Get();
    Entry.Lock = Result;
    return Result;
}

FCacheDatabase& FCacheDatabase::operator=(const FCacheDatabase& From)
{
    if (this == &From) return *this;

    decltype(Cache) NewCache;
    decltype(CacheUpdateCallback) NewCacheUpdateCallback;
    decltype(ListCached) NewListCached;
    decltype(ListCacheUpdateCallback) NewListCacheUpdateCallback;
    decltype(ListCacheUpdateRequired) NewListCacheUpdateRequired;
    decltype(ListUpdateContexts) NewListUpdateContexts;
    decltype(ListCachedUntil) NewListCachedUntil;
    decltype(DeletedFromListCache) NewDeletedFromListCache;
    decltype(UserDataLoaded) NewUserDataLoaded;
    {
        FScopeLock Lock(&From.Mutex);
        NewCache = From.Cache;
        NewCacheUpdateCallback = From.CacheUpdateCallback;
        NewListCached = From.ListCached;
        NewListCacheUpdateCallback = From.ListCacheUpdateCallback;
        NewListCacheUpdateRequired = From.ListCacheUpdateRequired;
        NewListUpdateContexts = From.ListUpdateContexts;
        NewListCachedUntil = From.ListCachedUntil;
        NewDeletedFromListCache = From.DeletedFromListCache;
        NewUserDataLoaded = From.UserDataLoaded;
    }
    {
        FScopeLock Lock(&Mutex);
        Cache = MoveTemp(NewCache);
        CacheUpdateCallback = MoveTemp(NewCacheUpdateCallback);
        ListCached = MoveTemp(NewListCached);
        ListCacheUpdateCallback = MoveTemp(NewListCacheUpdateCallback);
        ListCacheUpdateRequired = MoveTemp(NewListCacheUpdateRequired);
        ListUpdateContexts = MoveTemp(NewListUpdateContexts);
        ListCachedUntil = MoveTemp(NewListCachedUntil);
        DeletedFromListCache = MoveTemp(NewDeletedFromListCache);
        UserDataLoaded = MoveTemp(NewUserDataLoaded);
    }
    return *this;
}

void FCacheDatabase::DispatchNotification(TFunction<void()> Notification)
{
    for (auto* Batch = GNotificationBatch; Batch; Batch = Batch->Parent)
    {
        if (Batch->Cache == this)
        {
            Batch->Notifications.Add(MoveTemp(Notification));
            return;
        }
    }
    Notification();
}

void FCacheDatabase::DispatchNotifications(TArray<TFunction<void()>> Notifications)
{
    for (auto& Notification : Notifications)
    {
        DispatchNotification(MoveTemp(Notification));
    }
}

Gs2::Core::Model::FGs2ErrorPtr FCacheDatabase::ExecuteWithKeyLock(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    FCacheKey Key,
    const TFunction<Gs2::Core::Model::FGs2ErrorPtr()>& Action
)
{
    FNotificationBatch Batch(this);
    Gs2::Core::Model::FGs2ErrorPtr Error;
    {
        TSharedPtr<FCriticalSection> LockObject = GetLockObject(Kind, ParentKey, Key);
        FScopeLock Lock(LockObject.Get());
        Error = Action();
    }
    return Error;
}

void FCacheDatabase::ExecuteWithDeferredNotifications(const TFunction<void()>& Action)
{
    FNotificationBatch Batch(this);
    Action();
}

void FCacheDatabase::Clear()
{
    TArray<TFunction<void()>> Refetch;
    {
        FScopeLock Lock(&Mutex);
        for (const auto& Kind : CacheUpdateCallback)
            for (const auto& Parent : Kind.Value)
                for (const auto& Key : Parent.Value)
                    for (const auto& Entry : Key.Value)
                        if (Entry.Value.Refetch) Refetch.Add(Entry.Value.Refetch);
        for (const auto& Kind : ListCacheUpdateCallback)
            for (const auto& Parent : Kind.Value)
                for (const auto& Entry : Parent.Value)
                    if (Entry.Value.Refetch) Refetch.Add(Entry.Value.Refetch);
        Cache.Reset(); ListCached.Reset(); ListCacheUpdateRequired.Reset(); ListUpdateContexts.Reset();
    ListCachedUntil.Reset(); DeletedFromListCache.Reset(); UserDataLoaded.Reset();
    }
    DispatchNotifications(MoveTemp(Refetch));
}

void FCacheDatabase::ClearAndAllUnsubscribe()
{
    FScopeLock Lock(&Mutex);
    Cache.Reset(); CacheUpdateCallback.Reset(); ListCached.Reset();
    ListCacheUpdateCallback.Reset(); ListCacheUpdateRequired.Reset(); ListUpdateContexts.Reset();
    ListCachedUntil.Reset(); DeletedFromListCache.Reset(); UserDataLoaded.Reset();
}

// ReplaceLists で入れた一覧の期限。期限では消えない
static constexpr int64 PinnedUntil = MAX_int64;

// ReplaceLists で入れた一覧か。全件がそろっていて期限も無いので、ほかの応答に付いてきたモデルや、
// 先に始まっていた一覧の取得では書き換えない
bool FCacheDatabase::IsListPinnedLocked(const FTypeName& Kind, const FParentCacheKey& ParentKey) const
{
    const auto* Untils = ListCachedUntil.Find(Kind);
    const auto* Until = Untils ? Untils->Find(ParentKey) : nullptr;
    return Until && *Until == PinnedUntil;
}

int32 FCacheDatabase::ReplaceLists(const FTypeName& Kind, const FString& ParentKeyPrefix, const TArray<FListItem>& Items)
{
    int32 Count = 0;
    TArray<TFunction<void()>> Notifications;
    {
        FScopeLock Lock(&Mutex);
        TMap<FParentCacheKey, TMap<FCacheKey, TTuple<FGs2ObjectPtr, int64>>> Lists;
        for (const auto& Item : Items)
        {
            Lists.FindOrAdd(Item.ParentKey).Add(Item.Key, TTuple<FGs2ObjectPtr, int64>(Item.Obj, PinnedUntil));
        }

        TSet<FParentCacheKey> Missing;
        const auto AddMissing = [&](const FParentCacheKey& ParentKey)
        {
            if (ParentKey.StartsWith(ParentKeyPrefix, ESearchCase::CaseSensitive) && !Lists.Contains(ParentKey)) Missing.Add(ParentKey);
        };
        if (const auto* Parents = Cache.Find(Kind)) for (const auto& Parent : *Parents) AddMissing(Parent.Key);
        if (const auto* Parents = ListCached.Find(Kind)) for (const auto& ParentKey : *Parents) AddMissing(ParentKey);
        if (const auto* Parents = ListCacheUpdateCallback.Find(Kind)) for (const auto& Parent : *Parents) AddMissing(Parent.Key);
        for (const auto& ParentKey : Missing)
        {
            if (const auto* Parents = Cache.Find(Kind))
                if (const auto* Entries = Parents->Find(ParentKey))
                    for (const auto& Entry : *Entries) Notifications.Append(GetItemRefetchCallbacksLocked(Kind, ParentKey, Entry.Key));
            TArray<TFunction<void()>> Refetch;
            ClearListCacheLocked(Kind, ParentKey, Refetch);
            Notifications.Append(MoveTemp(Refetch));
        }

        for (auto& List : Lists)
        {
            const auto& ParentKey = List.Key;
            TMap<FCacheKey, TTuple<FGs2ObjectPtr, int64>> Before;
            if (auto* Parents = Cache.Find(Kind)) Parents->RemoveAndCopyValue(ParentKey, Before);
            const auto* Parents = CacheUpdateCallback.Find(Kind);
            const auto* Callbacks = Parents ? Parents->Find(ParentKey) : nullptr;
            for (const auto& Entry : List.Value)
            {
                Before.Remove(Entry.Key);
                const auto* Subscriptions = Callbacks ? Callbacks->Find(Entry.Key) : nullptr;
                if (!Subscriptions) continue;
                for (const auto& Subscription : *Subscriptions)
                    if (Subscription.Value.Update)
                        Notifications.Add([Update = Subscription.Value.Update, Obj = Entry.Value.Key] { Update(Obj); });
            }
            for (const auto& Entry : Before) Notifications.Append(GetItemRefetchCallbacksLocked(Kind, ParentKey, Entry.Key));

            Count += List.Value.Num();
            Cache.FindOrAdd(Kind).Add(ParentKey, MoveTemp(List.Value));
            ListCached.FindOrAdd(Kind).Add(ParentKey);
            ListCachedUntil.FindOrAdd(Kind).Add(ParentKey, PinnedUntil);
            if (auto* Deleted = DeletedFromListCache.Find(Kind)) Deleted->Remove(ParentKey);
            if (auto* Required = ListCacheUpdateRequired.Find(Kind)) Required->Remove(ParentKey);
            Notifications.Append(GetListCallbacksLocked(Kind, ParentKey));
        }
    }
    DispatchNotifications(MoveTemp(Notifications));
    return Count;
}

static int64 NewCacheExpiry()
{
    return (FDateTime::Now() + FTimespan::FromMinutes(DefaultCacheMinutes)).ToUnixTimestamp();
}

static FString UserDataKey(const FString& UserId, const TOptional<int32>& TimeOffset)
{
    return UserId + TEXT(":") + FString::FromInt(TimeOffset.Get(0));
}

void FCacheDatabase::SetUserDataLoaded(const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset)
{
    if (!UserId.IsSet()) return;
    FScopeLock Lock(&Mutex);
    FUserDataLoaded Loaded;
    Loaded.Until = NewCacheExpiry();
    UserDataLoaded.Add(UserDataKey(*UserId, TimeOffset), MoveTemp(Loaded));
}

void FCacheDatabase::MarkListCachedIfUserDataLoadedLocked(const FTypeName& Kind, const FParentCacheKey& ParentKey, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset)
{
    if (!UserId.IsSet()) return;
    if (const auto* Cached = ListCached.Find(Kind); Cached && Cached->Contains(ParentKey)) return;
    const auto* Loaded = UserDataLoaded.Find(UserDataKey(*UserId, TimeOffset));
    if (!Loaded || Loaded->Until < FDateTime::Now().ToUnixTimestamp()) return;
    if (const auto* Cleared = Loaded->Cleared.Find(Kind); Cleared && Cleared->Contains(ParentKey)) return;
    ListCached.FindOrAdd(Kind).Add(ParentKey);
    ListCachedUntil.FindOrAdd(Kind).Add(ParentKey, Loaded->Until);
}

void FCacheDatabase::MarkListCachedIfUserDataLoaded(const FTypeName& Kind, const FParentCacheKey& ParentKey, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset)
{
    FScopeLock Lock(&Mutex);
    MarkListCachedIfUserDataLoadedLocked(Kind, ParentKey, UserId, TimeOffset);
}

bool FCacheDatabase::IsListCompleteLocked(const FTypeName& Kind, const FParentCacheKey& ParentKey, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset, int64* OutUntil)
{
    MarkListCachedIfUserDataLoadedLocked(Kind, ParentKey, UserId, TimeOffset);
    const auto* Cached = ListCached.Find(Kind);
    if (!Cached || !Cached->Contains(ParentKey)) return false;
    if (const auto* Required = ListCacheUpdateRequired.Find(Kind); Required && Required->Contains(ParentKey)) return false;
    const auto* Untils = ListCachedUntil.Find(Kind);
    const auto* Until = Untils ? Untils->Find(ParentKey) : nullptr;
    if (!Until || *Until < FDateTime::Now().ToUnixTimestamp()) return false;
    if (OutUntil) *OutUntil = *Until;
    return true;
}

bool FCacheDatabase::IsKnownAbsentLocked(const FTypeName& Kind, const FParentCacheKey& ParentKey, const FCacheKey& Key, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset, int64* OutUntil)
{
    if (!IsListCompleteLocked(Kind, ParentKey, UserId, TimeOffset, OutUntil)) return false;
    if (const auto* Parents = DeletedFromListCache.Find(Kind))
        if (const auto* Keys = Parents->Find(ParentKey); Keys && Keys->Contains(Key)) return false;
    if (const auto* Parents = Cache.Find(Kind))
        if (const auto* Entries = Parents->Find(ParentKey); Entries && Entries->Contains(Key)) return false;
    return true;
}

bool FCacheDatabase::IsKnownAbsent(const FTypeName& Kind, const FParentCacheKey& ParentKey, const FCacheKey& Key, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset)
{
    FScopeLock Lock(&Mutex);
    return IsKnownAbsentLocked(Kind, ParentKey, Key, UserId, TimeOffset);
}

bool FCacheDatabase::IsKnownAbsentByPrefix(const FTypeName& Kind, const FParentCacheKey& ParentKey, const FString& KeyPrefix, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset)
{
    FScopeLock Lock(&Mutex);
    if (!IsListCompleteLocked(Kind, ParentKey, UserId, TimeOffset)) return false;
    if (const auto* Parents = DeletedFromListCache.Find(Kind))
        if (const auto* Keys = Parents->Find(ParentKey))
            for (const auto& Key : *Keys)
                if (Key.StartsWith(KeyPrefix, ESearchCase::CaseSensitive)) return false;
    if (const auto* Parents = Cache.Find(Kind))
        if (const auto* Entries = Parents->Find(ParentKey))
            for (const auto& Entry : *Entries)
                if (Entry.Key.StartsWith(KeyPrefix, ESearchCase::CaseSensitive)) return false;
    return true;
}

bool FCacheDatabase::PutIfKnownAbsent(const FTypeName& Kind, const FParentCacheKey& ParentKey, const FCacheKey& Key, const FGs2ObjectPtr& Obj, const TOptional<FString>& UserId, const TOptional<int32>& TimeOffset)
{
    return PutInternal(Kind, ParentKey, Key, Obj, 0, [&](int64* OutUntil)
    {
        return IsKnownAbsentLocked(Kind, ParentKey, Key, UserId, TimeOffset, OutUntil);
    });
}

void FCacheDatabase::SetListCached(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    FGs2ObjectPtr UpdateContext
)
{
    TArray<TFunction<void()>> Callbacks;
    {
        FScopeLock Lock(&Mutex);
        if (IsListPinnedLocked(Kind, ParentKey)) return;
        Ensure(ListCached, Kind).Add(ParentKey);
        ListCachedUntil.FindOrAdd(Kind).Add(ParentKey, NewCacheExpiry());
        if (auto* Deleted = DeletedFromListCache.Find(Kind)) Deleted->Remove(ParentKey);
        if (auto* Required = ListCacheUpdateRequired.Find(Kind)) Required->Remove(ParentKey);

        if (UpdateContext)
        {
            Ensure(ListUpdateContexts, Kind).Add(ParentKey, UpdateContext);
        }
        Callbacks = GetListCallbacksLocked(Kind, ParentKey);
    }
    DispatchNotifications(MoveTemp(Callbacks));
}

void FCacheDatabase::SetListCacheUpdateRequired(
    FTypeName Kind,
    FParentCacheKey ParentKey
)
{
    TArray<TFunction<void()>> Refetch;
    {
        FScopeLock Lock(&Mutex);
        Ensure(ListCacheUpdateRequired, Kind).Add(ParentKey);
        auto* Contexts = ListUpdateContexts.Find(Kind);
        if (Contexts == nullptr || !Contexts->Contains(ParentKey))
        {
            ClearListCacheLocked(Kind, ParentKey, Refetch);
        }
        else Refetch = GetListRefetchCallbacksLocked(Kind, ParentKey);
    }
    DispatchNotifications(MoveTemp(Refetch));
}

void FCacheDatabase::ClearListCache(
    FTypeName Kind,
    FParentCacheKey ParentKey
)
{
    TArray<TFunction<void()>> Refetch;
    {
    FScopeLock Lock(&Mutex);
    UE_LOG(Gs2Log, VeryVerbose, TEXT("[%s][%s]: ClearListCache"), ToCStr(Kind), ToCStr(ParentKey));

    ClearListCacheLocked(Kind, ParentKey, Refetch);
    }
    DispatchNotifications(MoveTemp(Refetch));
}

void FCacheDatabase::Put(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    FCacheKey Key,
    FGs2ObjectPtr Obj,
    FDateTime Ttl
)
{
    if (Ttl.ToUnixTimestamp() < 0)
    {
        UE_LOG(Gs2Log, Error, TEXT("invalid ttl"))
    }
    PutInternal(Kind, ParentKey, Key, Obj, Ttl.ToUnixTimestamp(), TFunction<bool(int64*)>());
}

bool FCacheDatabase::PutInternal(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    FCacheKey Key,
    FGs2ObjectPtr Obj,
    int64 Until,
    const TFunction<bool(int64*)>& PreconditionLocked
)
{
    TArray<TFunction<void(FGs2ObjectPtr)>> ItemCallbacks;
    TArray<TFunction<void()>> ListCallbacks;
    {
        FScopeLock Lock(&Mutex);
        if (PreconditionLocked && !PreconditionLocked(&Until)) return false;
        if (IsListPinnedLocked(Kind, ParentKey)) return false;

        UE_LOG(Gs2Log, VeryVerbose, TEXT("[%s][%s][%s]: Put %p"), ToCStr(Kind), ToCStr(ParentKey), ToCStr(Key), &Obj);
        auto& Parent = Ensure(Ensure(Cache, Kind), ParentKey);
        const auto* Existing = Parent.Find(Key);
        const bool Changed = Existing == nullptr || !Existing->Key.IsValid() || Existing->Key != Obj;
        Parent.Add(Key, TTuple<FGs2ObjectPtr, int64>(Obj, Until));

        if (Changed)
        {
            if (auto* Callbacks = CacheUpdateCallback.Find(Kind))
                if (auto* Parents = Callbacks->Find(ParentKey))
                    if (auto* Entries = Parents->Find(Key))
                        for (const auto& Callback : *Entries)
                            if (Callback.Value.Update) ItemCallbacks.Add(Callback.Value.Update);
            ListCallbacks = GetListCallbacksLocked(Kind, ParentKey);
        }
    }
    for (auto& Callback : ItemCallbacks)
    {
        DispatchNotification([Callback, Obj] { Callback(Obj); });
    }
    DispatchNotifications(MoveTemp(ListCallbacks));
    return true;
}

void FCacheDatabase::Delete(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    FCacheKey Key
)
{
    DeleteUnless(Kind, ParentKey, Key, {});
}

void FCacheDatabase::DeleteUnless(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    FCacheKey Key,
    const TFunction<bool(const FGs2ObjectPtr&)>& Keep
)
{
    TArray<TFunction<void()>> ListRefetchCallbacks;
    TArray<TFunction<void()>> ListCallbacks;
    TArray<TFunction<void()>> ItemRefetchCallbacks;
    {
        FScopeLock Lock(&Mutex);
        if (Keep)
        {
            const auto* Parents = Cache.Find(Kind);
            const auto* Entries = Parents ? Parents->Find(ParentKey) : nullptr;
            const auto* Entry = Entries ? Entries->Find(Key) : nullptr;
            if (Entry && Entry->Value >= FDateTime::Now().ToUnixTimestamp() && Entry->Key.IsValid() && Keep(Entry->Key))
            {
                return;
            }
        }
        // 1 件だけ消すと、欠けた一覧が期限なしで残る。一覧ごと取り直させる
        if (IsListPinnedLocked(Kind, ParentKey)) ClearListCacheLocked(Kind, ParentKey, ListRefetchCallbacks);
        if (auto* Cache0 = Cache.Find(Kind))
        {
            if (auto* Cache1 = Cache0->Find(ParentKey))
            {
                UE_LOG(Gs2Log, VeryVerbose, TEXT("[%s][%s][%s]: Remove"), ToCStr(Kind), ToCStr(ParentKey), ToCStr(Key));
                Cache1->Remove(Key);
                if (Cache1->Num() == 0) Cache0->Remove(ParentKey);
            }
            if (Cache0->Num() == 0) Cache.Remove(Kind);
        }
        const auto* Cached = ListCached.Find(Kind);
        if (UserDataLoaded.Num() > 0 || (Cached && Cached->Contains(ParentKey)))
        {
            DeletedFromListCache.FindOrAdd(Kind).FindOrAdd(ParentKey).Add(Key);
        }
        ListCallbacks = GetListCallbacksLocked(Kind, ParentKey);
        ItemRefetchCallbacks = GetItemRefetchCallbacksLocked(Kind, ParentKey, Key);
    }
    DispatchNotifications(MoveTemp(ListRefetchCallbacks));
    DispatchNotifications(MoveTemp(ListCallbacks));
    DispatchNotifications(MoveTemp(ItemRefetchCallbacks));
}

static std::atomic<CallbackID> GCallbackID(1);

CallbackID FCacheDatabase::Subscribe(FTypeName Kind, FParentCacheKey ParentKey, FCacheKey Key, const TFunction<void(FGs2ObjectPtr)>& Callback, const TFunction<void()>& Refetch)
{
    const auto CallbackID = GCallbackID.fetch_add(1, std::memory_order_relaxed);
    FScopeLock Lock(&Mutex);
    Ensure(Ensure(Ensure(CacheUpdateCallback, Kind), ParentKey), Key).Add(CallbackID, FCacheSubscription{Callback, Refetch});
    return CallbackID;
}

void FCacheDatabase::Unsubscribe(FTypeName Kind, FParentCacheKey ParentKey, FCacheKey Key, CallbackID CallbackID)
{
    FScopeLock Lock(&Mutex);
    auto* K = CacheUpdateCallback.Find(Kind); if (!K) return;
    auto* P = K->Find(ParentKey); if (!P) return;
    auto* E = P->Find(Key); if (!E) return;
    E->Remove(CallbackID); if (E->Num() == 0) P->Remove(Key); if (P->Num() == 0) K->Remove(ParentKey); if (K->Num() == 0) CacheUpdateCallback.Remove(Kind);
}

CallbackID FCacheDatabase::ListSubscribe(FTypeName Kind, FParentCacheKey ParentKey, const TFunction<void()>& Callback, const TFunction<void()>& Refetch)
{
    const auto CallbackID = GCallbackID.fetch_add(1, std::memory_order_relaxed);
    FScopeLock Lock(&Mutex);
    Ensure(Ensure(ListCacheUpdateCallback, Kind), ParentKey).Add(CallbackID, FListSubscription{Callback, Refetch, TFunction<void(const TArray<FGs2ObjectPtr>&)>()});
    return CallbackID;
}

CallbackID FCacheDatabase::ListSubscribeTyped(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    const TFunction<void(const TArray<FGs2ObjectPtr>&)>& Callback,
    const TFunction<void()>& Refetch
)
{
    const auto CallbackID = GCallbackID.fetch_add(1, std::memory_order_relaxed);
    FScopeLock Lock(&Mutex);
    Ensure(Ensure(ListCacheUpdateCallback, Kind), ParentKey).Add(CallbackID, FListSubscription{TFunction<void()>(), Refetch, Callback});
    return CallbackID;
}

void FCacheDatabase::ListUnsubscribe(FTypeName Kind, FParentCacheKey ParentKey, CallbackID CallbackID)
{
    FScopeLock Lock(&Mutex);
    auto* K = ListCacheUpdateCallback.Find(Kind); if (!K) return;
    auto* P = K->Find(ParentKey); if (!P) return;
    P->Remove(CallbackID); if (P->Num() == 0) K->Remove(ParentKey); if (K->Num() == 0) ListCacheUpdateCallback.Remove(Kind);
}

bool FCacheDatabase::TryGet(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    FCacheKey Key,
    FGs2ObjectPtr* OutObject
)
{
    TArray<TFunction<void()>> ListRefetchCallbacks;
    bool Expired = false;
    {
        FScopeLock Lock(&Mutex);
        if (OutObject) *OutObject = nullptr;
        auto* Cache0 = Cache.Find(Kind);
        if (Cache0 == nullptr) return false;
        auto* Cache1 = Cache0->Find(ParentKey);
        if (Cache1 == nullptr) return false;
        auto* Data = Cache1->Find(Key);
        if (Data == nullptr) return IsListPinnedLocked(Kind, ParentKey);
        if (Data->Value < FDateTime::Now().ToUnixTimestamp())
        {
            ClearListCacheLocked(Kind, ParentKey, ListRefetchCallbacks);
            Expired = true;
        }
        else
        {
            if (OutObject) *OutObject = Data->Key;
            return true;
        }
    }
    if (Expired)
    {
        DispatchNotification([this, Kind, ParentKey, Key,
            ListRefetchCallbacks = MoveTemp(ListRefetchCallbacks)]() mutable
        {
            for (auto& Callback : ListRefetchCallbacks) Callback();
            TArray<TFunction<void()>> ListCallbacks;
            TArray<TFunction<void()>> ItemRefetchCallbacks;
            {
                FScopeLock Lock(&Mutex);
                ListCallbacks = GetListCallbacksLocked(Kind, ParentKey);
                ItemRefetchCallbacks = GetItemRefetchCallbacksLocked(Kind, ParentKey, Key);
            }
            DispatchNotifications(MoveTemp(ListCallbacks));
            DispatchNotifications(MoveTemp(ItemRefetchCallbacks));
        });
    }
    return false;
}

TArray<TFunction<void()>> FCacheDatabase::GetListCallbacksLocked(
    FTypeName Kind,
    FParentCacheKey ParentKey
)
{
    TArray<TFunction<void()>> Result;
    const auto* Callbacks0 = ListCacheUpdateCallback.Find(Kind);
    if (Callbacks0 == nullptr) return Result;
    const auto* Callbacks = Callbacks0->Find(ParentKey);
    if (Callbacks == nullptr) return Result;
    bool HasTypedUpdate = false;
    TArray<FListSubscription> Subscriptions;
    for (const auto& Callback : *Callbacks)
    {
        if (Callback.Value.TypedUpdate) HasTypedUpdate = true;
        Subscriptions.Add(Callback.Value);
    }
    if (!HasTypedUpdate)
    {
        for (const auto& Subscription : Subscriptions)
            if (Subscription.Update) Result.Add(Subscription.Update);
        return Result;
    }
    Result.Add([this, Kind, ParentKey, Subscriptions = MoveTemp(Subscriptions)]() mutable
    {
        TArray<FGs2ObjectPtr> Values;
        TArray<TFunction<void()>> RefetchCallbacks;
        if (!TryGetListSnapshot(Kind, ParentKey, Values, nullptr, RefetchCallbacks)) Values.Reset();
        DispatchNotifications(MoveTemp(RefetchCallbacks));
        for (const auto& Subscription : Subscriptions)
        {
            if (Subscription.Update) Subscription.Update();
            if (Subscription.TypedUpdate) Subscription.TypedUpdate(Values);
        }
    });
    return Result;
}

TArray<TFunction<void()>> FCacheDatabase::GetListRefetchCallbacksLocked(FTypeName Kind, FParentCacheKey ParentKey) const
{
    TArray<TFunction<void()>> Result;
    const auto* K = ListCacheUpdateCallback.Find(Kind); if (!K) return Result;
    const auto* P = K->Find(ParentKey); if (!P) return Result;
    for (const auto& Entry : *P) if (Entry.Value.Refetch) Result.Add(Entry.Value.Refetch);
    return Result;
}

void FCacheDatabase::ClearListCacheLocked(FTypeName Kind, FParentCacheKey ParentKey, TArray<TFunction<void()>>& RefetchCallbacks)
{
    if (auto* Cache0 = Cache.Find(Kind))
    {
        Cache0->Remove(ParentKey);
        if (Cache0->Num() == 0) Cache.Remove(Kind);
    }
    if (auto* Cached = ListCached.Find(Kind))
    {
        Cached->Remove(ParentKey);
        if (Cached->Num() == 0) ListCached.Remove(Kind);
    }
    if (auto* Required = ListCacheUpdateRequired.Find(Kind))
    {
        Required->Remove(ParentKey);
        if (Required->Num() == 0) ListCacheUpdateRequired.Remove(Kind);
    }
    if (auto* Contexts = ListUpdateContexts.Find(Kind))
    {
        Contexts->Remove(ParentKey);
        if (Contexts->Num() == 0) ListUpdateContexts.Remove(Kind);
    }
    if (auto* Untils = ListCachedUntil.Find(Kind)) Untils->Remove(ParentKey);
    if (auto* Deleted = DeletedFromListCache.Find(Kind)) Deleted->Remove(ParentKey);
    for (auto& Loaded : UserDataLoaded) Loaded.Value.Cleared.FindOrAdd(Kind).Add(ParentKey);
    RefetchCallbacks = GetListRefetchCallbacksLocked(Kind, ParentKey);
}

bool FCacheDatabase::TryGetListSnapshot(
    FTypeName Kind,
    FParentCacheKey ParentKey,
    TArray<FGs2ObjectPtr>& Objects,
    FGs2ObjectPtr* OutUpdateContext,
    TArray<TFunction<void()>>& RefetchCallbacks
)
{
    FScopeLock Lock(&Mutex);
    Objects.Reset();
    RefetchCallbacks.Reset();
    if (OutUpdateContext) *OutUpdateContext = nullptr;
    auto* Cached = ListCached.Find(Kind);
    if (Cached == nullptr || !Cached->Contains(ParentKey)) return false;
    if (OutUpdateContext)
    {
        if (auto* Required = ListCacheUpdateRequired.Find(Kind); Required && Required->Contains(ParentKey))
            if (auto* Contexts = ListUpdateContexts.Find(Kind))
                if (auto* Context = Contexts->Find(ParentKey)) *OutUpdateContext = *Context;
    }
    const auto Now = FDateTime::Now().ToUnixTimestamp();
    auto* Parents = Cache.Find(Kind);
    auto* Entries = Parents ? Parents->Find(ParentKey) : nullptr;
    if (Entries == nullptr)
    {
        const auto* Untils = ListCachedUntil.Find(Kind);
        const auto* Until = Untils ? Untils->Find(ParentKey) : nullptr;
        if (!Until || *Until >= Now) return true;
        if (OutUpdateContext) *OutUpdateContext = nullptr;
        ClearListCacheLocked(Kind, ParentKey, RefetchCallbacks);
        return false;
    }
    for (const auto& Entry : *Entries)
    {
        if (Entry.Value.Value < Now)
        {
            if (OutUpdateContext) *OutUpdateContext = nullptr;
            ClearListCacheLocked(Kind, ParentKey, RefetchCallbacks);
            return false;
        }
        if (Entry.Value.Key) Objects.Add(Entry.Value.Key);
    }
    return true;
}

TArray<TFunction<void()>> FCacheDatabase::GetItemRefetchCallbacksLocked(FTypeName Kind, FParentCacheKey ParentKey, FCacheKey Key) const
{
    TArray<TFunction<void()>> Result;
    const auto* K = CacheUpdateCallback.Find(Kind); if (!K) return Result;
    const auto* P = K->Find(ParentKey); if (!P) return Result;
    const auto* E = P->Find(Key); if (!E) return Result;
    for (const auto& Entry : *E) if (Entry.Value.Refetch) Result.Add(Entry.Value.Refetch);
    return Result;
}

// template<class TKind>
// TArray<TSharedPtr<TKind>> List(
//     FTypeName Kind,
//     FParentCacheKey ParentKey
// )
// {
//     auto* Cache0 = Cache.Find(Kind);
//     if (Cache0 == nullptr) return TArray<TSharedPtr<TKind>>();
//     auto* Cache1 = Cache0->Find(ParentKey);
//     if (Cache1 == nullptr) return TArray<TSharedPtr<TKind>>();
//     TArray<TSharedPtr<TKind>> Result;
//     for (auto Item : *Cache1)
//     {
//         auto Key = Item.Key;
//         auto Data = Item.Value;
//         if (Data.Value < FDateTime::Now().ToUnixTimestamp())
//         {
//             ClearListCache(Kind, ParentKey);
//             return TArray<TSharedPtr<TKind>>();
//         }
//         Result.Add(*static_cast<TSharedPtr<TKind>*>(static_cast<Gs2Object*>(&Data.Key)));
//     }
//     return Result;
// }

}
