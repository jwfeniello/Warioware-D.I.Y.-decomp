#include "wwdiy/center.h"

struct TransferWorker;

extern "C" {
extern CenterWork *gCenterWork;
TransferWorker **GetTransferHolder(void);
int Transfer_IsNdRequestPending(TransferWorker **);
int Transfer_IsDownloadRunning(TransferWorker **);
int Transfer_RequestOperationBEnabled(TransferWorker **, int);
int Transfer_HasDownloadFailed(TransferWorker **);
void Transfer_ClearDownloadFailed(TransferWorker **);
void Transfer_SetNdAttributes(TransferWorker **, char *, char *, char *);
void Transfer_RequestFile(TransferWorker **, CenterNdFile *file, u8 *buffer, int size);
int IsPacking(CenterScene *);
int IsWindowClosed(CenterScene *);
void CopyPackedCreation(CenterScene *, void *to, int size, int offset);
void UnpackCreation(CenterScene *, void *to, int size, int offset);
unsigned *GetWeeklySortKey(CenterScene *, int game);
u8 *GetWeeklyDate(CenterScene *, int game);
unsigned *GetBigNameSortKey(CenterScene *, int game);
u8 *GetBigNameDate(CenterScene *, int game);
u8 *GetBigNameLastDay(CenterScene *, int game);
void UploadBigNameTiles(CenterScene *);
void CheckStoreGames(CenterScene *, int from, int to, u8 *states, u8 *owned, u8 *headers,
                     unsigned *sortKeys, u8 *dates, u8 *lastDays);
}

/* Games of the list checked in one frame */
#define GAMES_PER_FRAME 2

#pragma always_inline on
static inline CenterStore *Store() { return &gCenterWork->store; }
static inline const int &Min(const int &a, const int &b) { return b < a ? b : a; }
/* Switches the download service on; true until it runs. */
static inline bool IsDownloadServiceStarting() {
    return !Transfer_RequestOperationBEnabled(GetTransferHolder(), 1);
}

/* Loads the list of the open store shelf in steps, one call a frame:
 *   1. asks the download service for the shelf's list file (WH, FH or TH),
 *   2. once it is there, unpacks it on a thread (or copies it when it was
 *      not packed),
 *   3. checks two games a frame (CheckStoreGames), which then appear.
 * A failed download or a wrong size marks the whole shelf "Out of Stock".
 * With finishOnly it does not begin a new download. */
extern "C" void StepStoreDownload(CenterScene *scene, int finishOnly) {
    TransferWorker **worker = GetTransferHolder();
    if (Transfer_IsNdRequestPending(worker))
        return;
    if (IsPacking(scene))
        return;
    CenterStore *store = Store();
    if (store->loading) {
        if (!scene->saveIdle)
            return;
        if (!Transfer_IsDownloadRunning(worker))
            store->loadFailed = 1;
        if (!store->received) {
            store->received = 1;
            store->loadDelay = 20;
        }
        int theme = store->loadTheme;
        u8 failed = store->loadFailed;
        u8 unpacking = store->unpacking;
        if (!unpacking && !failed) {
            u8 *data = 0;
            int size = 0;
            int fileSize = 0;
            switch (store->loadTab) {
            case CENTER_TAB_WEEKLY:
                data = store->weeklyData;
                size = Store()->weeklyCount * CENTER_WEEKLY_BYTES;
                fileSize = store->weeklyFile.size;
                break;
            case CENTER_TAB_BIG_NAMES:
                data = store->bigNameData;
                size = Store()->bigNameCount * CENTER_BIG_NAME_BYTES;
                fileSize = store->bigNameFile.size;
                break;
            case CENTER_TAB_THEMES:
                data = store->themeData[theme];
                size = Store()->themeItemCounts[theme] * CENTER_THEME_BYTES;
                fileSize = store->themeFiles[theme].size;
                break;
            }
            if (data) {
                if (size == fileSize)
                    CopyPackedCreation(scene, data, size, 0);
                else
                    UnpackCreation(scene, data, size, 0);
                store->unpacking = 1;
                return;
            }
        }

        int from = store->loadItem;
        u8 *owned;
        unsigned *sortKeys = 0;
        int count = 0;
        store->loadItem += GAMES_PER_FRAME;
        u8 *states = 0;
        owned = 0;
        u8 *headers = 0;
        u8 *dates = 0;
        u8 *lastDays = 0;
        u8 *loaded = 0;
        int size = 0;
        bool done = false;
        switch (store->loadTab) {
        case CENTER_TAB_WEEKLY:
            count = Store()->weeklyCount;
            states = store->weeklyStates;
            owned = store->weeklyOwned;
            headers = Store()->weeklyData;
            sortKeys = GetWeeklySortKey(scene, 0);
            dates = GetWeeklyDate(scene, 0);
            lastDays = 0;
            loaded = &store->weeklyLoaded;
            size = Store()->weeklyCount * CENTER_WEEKLY_BYTES;
            break;
        case CENTER_TAB_BIG_NAMES:
            count = Store()->bigNameCount;
            states = store->bigNameStates;
            owned = store->bigNameOwned;
            headers = Store()->bigNameData;
            sortKeys = GetBigNameSortKey(scene, 0);
            dates = GetBigNameDate(scene, 0);
            lastDays = GetBigNameLastDay(scene, 0);
            loaded = &store->bigNameLoaded;
            size = Store()->bigNameCount * CENTER_BIG_NAME_BYTES;
            if (from == 0)
                UploadBigNameTiles(scene);
            break;
        case CENTER_TAB_THEMES:
            count = Store()->themeItemCounts[theme];
            states = store->themeStates[theme];
            owned = store->themeOwned[theme];
            headers = Store()->themeData[theme];
            loaded = &store->themeLoaded[theme];
            size = Store()->themeItemCounts[theme] * CENTER_THEME_BYTES;
            break;
        }

        int to = Min(count, from + GAMES_PER_FRAME);
        if (from >= to) {
            done = true;
        } else if (from == 0 && (failed || size != scene->transferSize)) {
            for (int i = 0; i < count; i++)
                states[i] = CENTER_GAME_OUT_OF_STOCK;
            done = true;
        } else {
            CheckStoreGames(scene, from, to, states, owned, headers, sortKeys, dates, lastDays);
        }
        if (done && loaded)
            *loaded = 1;
        if (!done)
            return;
        store->loading = 0;
        store->unpacking = 0;
        store->loadFailed = 0;
        scene->storeListDirty = 1;
    }

    if (!IsWindowClosed(scene))
        return;
    if (finishOnly)
        return;
    if (IsDownloadServiceStarting())
        return;
    if (Transfer_HasDownloadFailed(worker)) {
        Transfer_ClearDownloadFailed(worker);
        return;
    }
    if (store->loadDelay > 0)
        return;
    CenterNdFile *file = 0;
    u8 *buffer = scene->transferBuffer;
    unsigned size = 0;
    switch (store->tab) {
    case CENTER_TAB_WEEKLY:
        if (!store->weeklyLoaded && store->weeklyCount) {
            file = &store->weeklyFile;
            size = sizeof(store->weeklyData);
        }
        break;
    case CENTER_TAB_BIG_NAMES:
        if (!store->bigNameLoaded && store->bigNameCount) {
            file = &store->bigNameFile;
            size = sizeof(store->bigNameData);
        }
        break;
    case CENTER_TAB_THEMES: {
        int theme = store->theme;
        if (!store->themeLoaded[theme] && store->themeItemCounts[theme]) {
            file = &store->themeFiles[theme];
            size = sizeof(store->themeData[theme]);
        }
        break;
    }
    }
    if (buffer == scene->transferBuffer && size > sizeof(scene->transferBuffer))
        size = 0;
    if (file && size) {
        Transfer_SetNdAttributes(worker, file->attributes[0], file->attributes[1], file->attributes[1]);
        Transfer_RequestFile(worker, file, buffer, size);
        store->loading = 1;
        store->received = 0;
        store->loadTab = store->tab;
        store->loadTheme = store->theme;
        store->loadSize = size;
        store->loadItem = 0;
    }
}
