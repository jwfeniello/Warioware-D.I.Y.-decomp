typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
extern u8 gSaveManagerHigh[];
void ClearBlenderStageScores(u8 *, int), ShowStageScorePanel(ShopScene *, int);
}

/* First button of the "Delete high scores?" window (step 92): clears the
 * selected stage's scores (SaveRecord.stageScores[gShopSlot]), marks
 * the save dirty and saves it, shows the (now zero) score digits, stops
 * secondaryActionButtons[1] and plays sound 36. */
extern "C" void DeleteStageScores(ShopScene *scene) {
  ClearBlenderStageScores(gSaveManager, gShopSlot);
  gSaveManagerHigh[0xb08] = 1; /* SaveManager.dirty */
  if (gSaveManagerHigh[0xb08])
    WriteSaveAndWait(gSaveManager);
  ShowStageScorePanel(scene, 1);
  SetMotionReverse(&scene->secondaryActionButtons[1], 0);
  PlaySoundEffect(scene->base.sounds[0], 36);
}
