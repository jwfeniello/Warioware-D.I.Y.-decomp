/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepStoreDownload ov005_021f2db0_usa_Function
#define GetTransferContext_020263b8 target_020263b8
#define CheckStoreGames target_021f01d0
#define Transfer_HasPendingNetworkFlags target_02026704
#define IsPacking target_02203400
#define Transfer_GetByte31E4 target_020266f4
#define CopyPackedCreation target_02203508
#define UnpackCreation target_022034c8
#define GetWeeklySortKey target_021f096c
#define GetWeeklyDate target_021f0a24
#define GetBigNameSortKey target_021f0ac8
#define GetBigNameDate target_021f0b84
#define GetBigNameLastDay target_021f0bbc
#define LoadTransferColumnTiles target_021f0bf0
#define IsWindowClosed target_02202b90
#define Transfer_RequestOperationBEnabled target_020266e4
#define Transfer_GetByte31E7 target_02026714
#define SetTransferFlag314B target_02026724
#define Transfer_SetPendingRequest target_02026738
#define SetTransferRequest16C target_020267b0
/* NAMES END */
#include "wwdiy/center.h"
/* Packed size of the largest list, with room for the bio: transferBuffer */
#define LIST_BUFFER_SIZE 0x111f4
#define GAMES_PER_FRAME 2

extern "C" int GetTransferContext_020263b8(void);
extern "C" int Transfer_HasPendingNetworkFlags(int);
extern "C" int IsPacking(CenterScene *);
extern "C" int Transfer_GetByte31E4(int);
extern "C" void CopyPackedCreation(CenterScene *, void *, int, int);
extern "C" void UnpackCreation(CenterScene *, void *, int, int);
extern "C" int GetWeeklySortKey(CenterScene *, int);
extern "C" int GetWeeklyDate(CenterScene *, int);
extern "C" int GetBigNameSortKey(CenterScene *, int);
extern "C" int GetBigNameDate(CenterScene *, int);
extern "C" int GetBigNameLastDay(CenterScene *, int);
extern "C" void LoadTransferColumnTiles(CenterScene *);
extern "C" void CheckStoreGames(CenterScene *, int from, int to, u8 *states, u8 *owned,
                                               u8 *headers, int sortKeys, int dates, int lastDays);
extern "C" int IsWindowClosed(CenterScene *);
extern "C" int Transfer_RequestOperationBEnabled(int, int);
extern "C" int Transfer_GetByte31E7(int);
extern "C" void SetTransferFlag314B(int);
extern "C" void Transfer_SetPendingRequest(int, char *, char *, char *);
extern "C" void SetTransferRequest16C(int, CenterNdFile *, u8 *, int);
extern "C" CenterWork *gCenterWork;

/* Loads the list of the open store shelf in steps, one call a frame:
 *   1. asks the download service for the shelf's list file (WH, FH or TH),
 *   2. once it is there, unpacks it on a thread (or copies it when it was
 *      not packed),
 *   3. checks two games a frame (CheckStoreGames), which then appear.
 * A failed download or a wrong size marks the whole shelf "Out of Stock".
 * With finishOnly it does not begin a new download. */
extern "C" void StepStoreDownload(CenterScene *scene, int finishOnly) {
    int worker = GetTransferContext_020263b8();
    if (Transfer_HasPendingNetworkFlags(worker) != 0)
        return;
    if (IsPacking(scene) != 0)
        return;
    CenterStore *store = &gCenterWork->store;
    if (store->loading != 0) {
        if (scene->saveIdle == 0)
            return;
        if (Transfer_GetByte31E4(worker) == 0)
            store->loadFailed = 1;
        if (store->received == 0) {
            store->received = 1;
            store->loadDelay = 0x14;
        }
        int unpacking = store->unpacking;
        int failed = store->loadFailed;
        int theme = store->loadTheme;
        if (unpacking == 0 && failed == 0) {
            int tab = store->loadTab;
            u8 *data = 0;
            int size = 0, fileSize = 0;
            if (tab == CENTER_TAB_WEEKLY) {
                CenterWork *work = gCenterWork;
                data = store->weeklyData;
                size = work->store.weeklyCount * CENTER_WEEKLY_BYTES;
                fileSize = store->weeklyFile.size;
            } else if (tab == CENTER_TAB_BIG_NAMES) {
                CenterWork *work = gCenterWork;
                data = store->bigNameData;
                size = work->store.bigNameCount * CENTER_BIG_NAME_BYTES;
                fileSize = store->bigNameFile.size;
            } else if (tab == CENTER_TAB_THEMES) {
                CenterWork *work = gCenterWork;
                data = store->themeData[theme];
                size = work->store.themeItemCounts[theme] * CENTER_THEME_BYTES;
                fileSize = store->themeFiles[theme].size;
            }
            if (data != 0) {
                if (size == fileSize)
                    CopyPackedCreation(scene, data, size, 0);
                else
                    UnpackCreation(scene, data, size, 0);
                store->unpacking = 1;
                return;
            }
        }
        int from = store->loadItem;
        store->loadItem = store->loadItem + GAMES_PER_FRAME;
        int sortKeys = 0, count = 0, dates = 0, lastDays = 0;
        u8 *owned = 0, *headers = 0, *states = 0, *loaded = 0;
        int size = 0, done = 0;
        int tab = store->loadTab;
        if (tab == CENTER_TAB_WEEKLY) {
            CenterWork *work = gCenterWork;
            count = work->store.weeklyCount;
            states = store->weeklyStates;
            owned = store->weeklyOwned;
            headers = work->store.weeklyData;
            sortKeys = GetWeeklySortKey(scene, 0);
            dates = GetWeeklyDate(scene, 0);
            lastDays = 0;
            loaded = &store->weeklyLoaded;
            size = gCenterWork->store.weeklyCount * CENTER_WEEKLY_BYTES;
        } else if (tab == CENTER_TAB_BIG_NAMES) {
            CenterWork *work = gCenterWork;
            count = work->store.bigNameCount;
            states = store->bigNameStates;
            owned = store->bigNameOwned;
            headers = work->store.bigNameData;
            sortKeys = GetBigNameSortKey(scene, 0);
            dates = GetBigNameDate(scene, 0);
            lastDays = GetBigNameLastDay(scene, 0);
            size = gCenterWork->store.bigNameCount * CENTER_BIG_NAME_BYTES;
            loaded = &store->bigNameLoaded;
            if (from == 0)
                LoadTransferColumnTiles(scene);
        } else if (tab == CENTER_TAB_THEMES) {
            CenterWork *work = gCenterWork;
            states = store->themeStates[theme];
            count = work->store.themeItemCounts[theme];
            owned = store->themeOwned[theme];
            headers = work->store.themeData[theme];
            size = work->store.themeItemCounts[theme] * CENTER_THEME_BYTES;
            loaded = &store->themeLoaded[theme];
        }
        int next = from + GAMES_PER_FRAME;
        int to = next < count ? next : count;
        if (from >= to) {
            done = 1;
        } else if (from == 0 && !(failed == 0 && size == scene->transferSize)) {
            for (int i = 0; i < count; i++)
                states[i] = CENTER_GAME_OUT_OF_STOCK;
            done = 1;
        } else {
            CheckStoreGames(scene, from, to, states, owned, headers, sortKeys, dates,
                                           lastDays);
        }
        if (done != 0 && loaded != 0)
            *loaded = 1;
        if (done == 0)
            return;
        store->loading = 0;
        store->unpacking = 0;
        store->loadFailed = 0;
        scene->storeListDirty = 1;
    }
    if (IsWindowClosed(scene) == 0)
        return;
    if (finishOnly != 0)
        return;
    if (Transfer_RequestOperationBEnabled(GetTransferContext_020263b8(), 1) == 0)
        return;
    if (Transfer_GetByte31E7(worker) != 0) {
        SetTransferFlag314B(worker);
        return;
    }
    if (store->loadDelay > 0)
        return;
    u8 *buffer = scene->transferBuffer;
    CenterNdFile *file = 0;
    unsigned int size = 0;
    int tab = store->tab;
    if (tab == CENTER_TAB_WEEKLY) {
        if (store->weeklyLoaded == 0 && store->weeklyCount != 0) {
            file = &store->weeklyFile;
            size = sizeof(store->weeklyData);
        }
    } else if (tab == CENTER_TAB_BIG_NAMES) {
        if (store->bigNameLoaded == 0 && store->bigNameCount != 0) {
            file = &store->bigNameFile;
            size = sizeof(store->bigNameData);
        }
    } else if (tab == CENTER_TAB_THEMES) {
        int theme = store->theme;
        /* store->themeLoaded[theme]; the index is added to the offset first */
        if (((u8 *)store)[theme + OFFSET_OF(CenterStore, themeLoaded)] == 0 &&
            store->themeItemCounts[theme] != 0) {
            file = &store->themeFiles[theme];
            size = sizeof(store->themeData[0]);
        }
    }
    if (size > LIST_BUFFER_SIZE)
        size = 0;
    if (file != 0 && size != 0) {
        Transfer_SetPendingRequest(worker, file->attributes[0], file->attributes[1], file->attributes[1]);
        SetTransferRequest16C(worker, file, buffer, size);
        store->loading = 1;
        store->received = 0;
        store->loadTab = store->tab;
        store->loadTheme = store->theme;
        store->loadSize = size;
        store->loadItem = 0;
    }
}
