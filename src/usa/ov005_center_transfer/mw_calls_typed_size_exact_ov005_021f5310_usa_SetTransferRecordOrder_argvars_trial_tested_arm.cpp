/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SortStoreGames ov005_021f5310_usa_SetTransferRecordOrder_v0
#define SetSpriteAnimationIndex target_0200aa2c
#define GetWeeklySortKey target_021f096c
#define GetBigNameSortKey target_021f0ac8
#define SortStoreGamesByKey target_021f543c
#define SelectStoreCell target_021f43c0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
void SetSpriteAnimationIndex(void *, short);
void *GetWeeklySortKey(CenterScene *, int), *GetBigNameSortKey(CenterScene *, int);
void SortStoreGamesByKey(CenterScene *, void *keys), SelectStoreCell(CenterScene *, int);
}

/* Sorts the open shelf and shows the order's name ("Newest", "Oldest", "By
 * Title", or "Big Name" for names on that shelf). The themes stay in the
 * order of their list. */
extern "C" void SortStoreGames(CenterScene *scene, int sort) {
    CenterWork *work = gCenterWork;
    CenterStore *store = &work->store;
    store->sort = store->sortChoice = sort;
    int shown = gCenterWork->store.sort;
    short animation = shown + 84;
    if (gCenterWork->store.tab == CENTER_TAB_BIG_NAMES && shown == CENTER_SORT_NAME)
        animation = 87;
    {
        void *image = scene->storeSprites[CENTER_STORE_SORT_NAME].image;
        SetSpriteAnimationIndex(image, animation);
    }
    if (*(volatile int *)&gCenterWork->store.tab == CENTER_TAB_THEMES)
        sort = CENTER_SORT_LISTED;
    switch (sort) {
    case CENTER_SORT_REVERSED:
        for (u8 i = 0; i < gCenterWork->store.itemCount; ++i)
            gCenterWork->store.order[i] = gCenterWork->store.itemCount - 1 - i;
        break;
    case CENTER_SORT_LISTED:
        for (u8 i = 0; i < CENTER_WEEKLY_GAMES; ++i)
            gCenterWork->store.order[i] = i;
        break;
    case CENTER_SORT_NAME:
        SortStoreGamesByKey(scene, gCenterWork->store.tab == CENTER_TAB_WEEKLY
                                            ? GetWeeklySortKey(scene, 0)
                                            : GetBigNameSortKey(scene, 0));
        break;
    }
    SelectStoreCell(scene, -1);
    scene->storeListDirty = 1;
}
