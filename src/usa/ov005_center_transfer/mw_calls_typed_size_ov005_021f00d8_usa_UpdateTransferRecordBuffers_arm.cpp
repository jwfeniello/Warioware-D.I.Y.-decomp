/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateOwnedStoreGames ov005_021f00d8_usa_UpdateTransferRecordBuffers
#define FindOwnedStoreGames target_021f007c
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
void FindOwnedStoreGames(CenterScene *, u8 *headers, u8 *states, u8 *owned,
                                   unsigned count);
}

/* Looks up again which games of the store the player owns, on all shelves:
 * after a received game was put on the shelf. */
extern "C" void UpdateOwnedStoreGames(CenterScene *scene) {
    CenterStore *store = &gCenterWork->store;
    FindOwnedStoreGames(scene, gCenterWork->store.weeklyData, store->weeklyStates,
                                  store->weeklyOwned, gCenterWork->store.weeklyCount);
    FindOwnedStoreGames(scene, gCenterWork->store.bigNameData, store->bigNameStates,
                                  store->bigNameOwned, gCenterWork->store.bigNameCount);
    for (unsigned i = 0; i < gCenterWork->store.themeCount; i++) {
        FindOwnedStoreGames(scene, gCenterWork->store.themeData[i],
                                      store->themeStates[i], store->themeOwned[i],
                                      gCenterWork->store.themeItemCounts[i]);
    }
}
