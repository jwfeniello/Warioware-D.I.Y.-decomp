/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCenterStore ov005_021dee44_usa_InitializeTransferStateFields
/* NAMES END */
#include "wwdiy/center.h"

/* Starts the NinSoft Store empty (CenterWork.store): first shelf, first
 * row, nothing downloaded. */
extern "C" void ResetCenterStore(CenterStore *store) {
  store->tab = CENTER_TAB_WEEKLY;
  store->row = 0;
  store->fromRow = 0;
  store->toRow = 0;
  store->unknown10 = 0;
  store->scrollOffset = 0;
  store->scrollFrame = 0;
  store->repeatTimer = 0;
  store->cell = 0;
  store->item = 0;
  store->sort = CENTER_SORT_REVERSED;
  store->sortChoice = 0;
  store->theme = 0;
  store->rowCount = 0;
  store->itemCount = 0;
  store->thumbHeight = 0;
  store->thumbSegments = 0;
  store->thumbRange = 0;
  store->dragX = 0;
  store->dragY = 0;
  store->dragStart = 0;
  store->dragStill = 1;
  store->closed = 0;
  store->weeklyEnded = 0;
  store->listFileCount = 0;
  store->weeklyCount = 0;
  store->weeklyLoaded = 0;
  store->bigNameCount = 0;
  store->bigNameLoaded = 0;
  store->themeCount = 0;
  store->contestCount = 0;
  store->loading = 0;
  store->unpacking = 0;
  store->loadFailed = 0;
  store->loadDelay = 0;
  for (int i = 0; i < CENTER_THEMES; i++) {
    store->themeItemCounts[i] = 0;
    store->themeLoaded[i] = 0;
  }
}
