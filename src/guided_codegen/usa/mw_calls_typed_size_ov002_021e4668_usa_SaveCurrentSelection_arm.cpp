/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteStageScores ov002_021e4668_usa_SaveCurrentSelection
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define ClearMenuEntryScores target_02028600
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowStageScorePanel target_021eafa8
#define SetAnimationActive target_0200ee2c
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManagerHigh[], gSaveManager[];
extern int gShopSlot;
void ClearMenuEntryScores(u8 *, int), CommitSaveWithWorkerSync(u8 *),
    ShowStageScorePanel(ShopScene *, int), SetAnimationActive(MenuSprite *, int),
    PlaySoundEffect(u8 *, int);
}

/* First button of the "Delete high scores?" window (step 92): clears the
 * selected stage's scores (SaveRecord.menuEntryScores[gShopSlot]), marks
 * the save dirty and saves it, shows the (now zero) score digits, stops
 * secondaryActionButtons[1] and plays sound 36. */
extern "C" void DeleteStageScores(ShopScene *scene) {
  ClearMenuEntryScores(gSaveManager, gShopSlot);
  gSaveManagerHigh[0xb08] = 1; /* SaveManager.dirty */
  if (gSaveManagerHigh[0xb08])
    CommitSaveWithWorkerSync(gSaveManager);
  ShowStageScorePanel(scene, 1);
  SetAnimationActive(&scene->secondaryActionButtons[1], 0);
  PlaySoundEffect(scene->base.sounds[0], 36);
}
