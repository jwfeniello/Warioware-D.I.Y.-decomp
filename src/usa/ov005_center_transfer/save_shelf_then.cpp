#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_menu_ui.h"

/* Entries of the callback table, by number. */
#define gStep146StartShelfSave SaveShelfThen_data_02205430
typedef void (CenterScene::*Callback)();
extern "C" Callback gStep146StartShelfSave;
extern "C" SaveManager gSaveManager;
extern "C" void StartLinkStep(CenterScene *, Callback),
    ShowSavingWindow(CenterScene *, Callback),
    SetShelfSlotEntry(SaveManager *, int kind, int slot, int entry);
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
