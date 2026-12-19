/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetStoreGameHeader ov005_021f5bb4_usa_GetTransferRecordData
#define GetStoreGameState target_021f5c58
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
u8 GetStoreGameState(CenterScene *, int);
}

/* The CreationHeader of game `index` on the open store shelf, or null while
 * it is not ready. */
extern "C" u8 *GetStoreGameHeader(CenterScene *scene, int index) {
    CenterStore *store = &gCenterWork->store;
    if (GetStoreGameState(scene, index) == CENTER_GAME_READY)
        switch (store->tab) {
        case CENTER_TAB_WEEKLY:
            return gCenterWork->store.weeklyData + index * SAVE_HEADER_SIZE;
        case CENTER_TAB_BIG_NAMES:
            return gCenterWork->store.bigNameData + index * SAVE_HEADER_SIZE;
        case CENTER_TAB_THEMES:
            return gCenterWork->store.themeData[gCenterWork->store.theme] +
                   index * SAVE_HEADER_SIZE;
        }
    return 0;
}
