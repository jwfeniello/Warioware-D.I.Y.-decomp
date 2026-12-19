/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeSceneOverlays main_020273f0_usa_typed
#define ClearShelfSlot main_02028b6c_usa_typed
#define PrepareExtraShelfSlot main_0202b428_usa_typed
#define LoadSceneOverlays target_02027794
#define OnCenterOverlayLoaded target_021e0bb8
#define ClearGameSlotTables target_02028b90
/* NAMES END */
#include "wwdiy/save.h"
#include "wwdiy/scene_manager.h"

int LoadSceneOverlays(struct SceneFactory *factory, int mode);
int OnCenterOverlayLoaded();
void ClearGameSlotTables(SaveRecord *save, int kind, int slot);

/* Slot 3 of the scene factory: a scene suspended below another comes back. Loads
 * the overlays of its mode again; the Center has a step of its own after that,
 * which is empty. */
int ResumeSceneOverlays(struct SceneFactory *factory, int mode)
{
  int result;

  result = LoadSceneOverlays(factory, mode);
  if (mode == SCENE_MODE_CENTER)
    return OnCenterOverlayLoaded(result);
  return result;
}

/* Empties a place on the player's shelf of one kind (enum SaveKind), with the
 * sales and scores kept for it. */
void ClearShelfSlot(SaveRecord *save, int kind, int slot)
{
  save->groupSlots[kind][slot] = 0;
  ClearGameSlotTables(save, kind, slot);
}

#define EXTRA_SHELF_SLOT 90            /* behind the 90 places the shelf shows */

/* Gets the place behind the shelf ready for a creation that came over the
 * network: the creation to write is the one in the second work buffer. */
void PrepareExtraShelfSlot(SaveManager *save, int kind)
{
  save->record.groupSlots[kind][EXTRA_SHELF_SLOT] = (short)SLOT_PLACEHOLDER;
  save->writeRecord = (CreationHeader *)save->workBuffers[1];
}
