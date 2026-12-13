/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartShelfLoad main_0203efcc_usa_callback_request
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define UpdateSaveLoad target_0202c054
#define gShelfHandlers target_020c1bf4
#define gNoCallback target_020bfc00
#define LoadSaveRecordFromArchive target_0202bef8
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
/* gSaveWorkBuffer: gSaveManager + 0x3000, SaveManager.workBuffers[0]. */
extern "C" u8 gSaveWorkBuffer[], gSaveManager[];
extern "C" SceneCallback gShelfHandlers[];   /* the shelf's callback table, enum ShelfHandler */
extern "C" SceneCallback gNoCallback;
/* UpdateSaveLoad: nonzero when the save manager is idle. */
extern "C" int UpdateSaveLoad(void *manager, void *buffer),
    LoadSaveRecordFromArchive(void *manager, void *buffer, int kind, int source, int slot, struct SaveRecord *record);

/* Shelf loading step (SHELF_HANDLER_LOAD, on the button list): once the
 * save manager is idle, starts loading the selected slot's creation into
 * the work buffer; if that started, the step becomes
 * SHELF_HANDLER_LOAD_WAIT and the scene's onLoadStart runs. */
extern "C" void StartShelfLoad(Shelf *shelf) {
  u8 *buffer = gSaveWorkBuffer;
  if (!UpdateSaveLoad(gSaveManager, buffer))
    return;
  shelf->buttonList.step = gNoCallback;
  if (!LoadSaveRecordFromArchive(gSaveManager, buffer, shelf->kind, shelf->source, shelf->selected, shelf->record))
    return;
  shelf->buttonList.step = gShelfHandlers[SHELF_HANDLER_LOAD_WAIT];
  if (*(Callback *)&shelf->onLoadStart && shelf->list.receiver)
    (((Receiver *)shelf->list.receiver)->*(*(Callback *)&shelf->onLoadStart))(shelf);
}
