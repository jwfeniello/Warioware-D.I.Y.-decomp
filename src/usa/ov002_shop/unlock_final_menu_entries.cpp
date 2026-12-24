#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/save_access.h"

extern "C" {
extern MemberCallbackRecord gNoCallback;
void SetEntryAnimation(MenuSprite *, int state, int offset);
void SetControlVisibility(MenuSprite *, int visible);
int IsStageItemRowObtained(ShopScene *, int stage);
void LayOutFinalStageTiles(ShopScene *);
}

/* Announcement step for stage 18: unlocks the last stages (18-20, games of
 * all sections) in the save, sets save flag 0x20000, which makes them
 * exist, and shows their tiles; a played stage is greyed while a game of
 * its sections is missing. */
extern "C" void UnlockFinalMenuEntries(ShopScene *scene, u8 *widget) {
  *(MemberCallbackRecord *)(widget + 180) = gNoCallback;
  gSaveManager.dirty = 1;
  gSaveManager.Flags() |= 0x20000;
  for (int i = 18; i <= 20; i++) {
    if (gSaveManager.record.stageState[i] == 0)
      gSaveManager.record.stageState[i] = 1;
    u8 state = gSaveManager.record.stageState[i];
    scene->stageAvailable[i] = state >= 1;
    int forced = state == 2;
    if (forced)
      forced = IsStageItemRowObtained(scene, i) == 0;
    SetEntryAnimation(&scene->stageTiles[i], forced ? 1 : state, 0);
    SetControlVisibility(&scene->stageMarks[i], state == 1);
  }
  scene->flags2 |= 8;
  LayOutFinalStageTiles(scene);
}
