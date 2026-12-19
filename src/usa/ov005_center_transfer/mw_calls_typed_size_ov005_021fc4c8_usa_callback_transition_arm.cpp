/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveShelfThen ov005_021fc4c8_usa_callback_transition
#define gSaveManager target_021a2d24
#define SaveShelf target_020400f8
#define StartLinkStep target_021fc26c
#define ShowSavingWindow target_02201700
#define SetShelfSlotEntry target_0202a404
#define IsSaveDirty target_020400c8
#define SaveShelfThen_data_02205430 target_02205430
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep146StartShelfSave SaveShelfThen_data_02205430
typedef void (CenterScene::*Callback)();
extern "C" Callback gStep146StartShelfSave;
extern "C" SaveManager gSaveManager;
extern "C" void SaveShelf(Shelf *), StartLinkStep(CenterScene *, Callback),
    ShowSavingWindow(CenterScene *, Callback), SetShelfSlotEntry(SaveManager *, int kind, int slot, int entry);
extern "C" int IsSaveDirty(Shelf *);

/* Writes the shelf back to the save record. If that changed it, the card is
 * written behind the saving window and `next` runs when the window closes;
 * otherwise the extra slot is emptied and `next` runs at once. */
extern "C" void SaveShelfThen(CenterScene *scene, int kind, Callback next) {
    SaveShelf(&scene->shelf);
    scene->sendsCatalog = IsSaveDirty(&scene->shelf);
    if (scene->sendsCatalog) {
        scene->savingKind = kind;
        scene->root.flags |= SCENE_CONTROL_LOCKED;
        StartLinkStep(scene, gStep146StartShelfSave);
        ShowSavingWindow(scene, next);
    } else {
        SetShelfSlotEntry(&gSaveManager, scene->shelf.kind, SHELF_EXTRA_SLOT_ENTRY, 0);
        (scene->*next)();
    }
}
