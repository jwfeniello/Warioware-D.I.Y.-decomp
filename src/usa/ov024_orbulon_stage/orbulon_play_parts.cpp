#define STAGE_OWN_PROTOTYPES  /* here SetSpriteAnimationIfChanged takes an int */
#include "wwdiy/orbulon_stage.h"
#include "wwdiy/staff_roll.h"

extern "C" {
extern void *gActiveMessageVtable[];
void ConstructDisplayContainer(void *);
void QueueCanvasToVram(CanvasSurface *, int target, int offset);
void FillTilemapRange(BgLayer *, int cell);
void SetSpriteAnimationIfChanged(void *image, int animation);
}

/* Constructor of a text label (class CActiveMessage; StaffCaption has its
 * layout). */
extern "C" StaffCaption *ConstructOrbulonLabel(StaffCaption *label) {
  ConstructDisplayContainer(label);
  label->vtable = gActiveMessageVtable;
  label->unknownD8 = 0;
  return label;
}

/* Hook onPlay, when the microgame covers the stage: empties BG1 of both
 * screens. */
extern "C" void OrbulonStage_OnPlay(OrbulonStage *stage) {
  QueueCanvasToVram(&stage->blankTile, TARGET_MAIN_BG1, 0);
  QueueCanvasToVram(&stage->blankTile, TARGET_SUB_BG1, 0);
  FillTilemapRange(&gMainBg1, 0);
  FillTilemapRange(&gSubBg1, 0);
}

/* Hook onResult: the microgame has used BG2, so the sky pictures there
 * have to be loaded again. */
extern "C" void OrbulonStage_OnResult(OrbulonStage *stage) {
  stage->shownMainBg2 = ORBULON_NO_PICTURE;
  stage->shownSubBg2 = ORBULON_NO_PICTURE;
}

/* A hook this stage has nothing to do for. */
extern "C" void OrbulonStage_UpdateScoreScreen(void) {
}

/* Places the loose stage of the rocket at the middle of the screens: y is
 * its place on the top screen, and the bottom screen's is 256 pixels
 * further up. */
extern "C" void SetOrbulonLoosePartY(volatile OrbulonStage *stage, int y) {
  stage->loosePart[0].x = 128;
  stage->loosePart[0].y = y;
  stage->loosePart[1].x = 128;
  stage->loosePart[1].y = y - 256;
}

/* The pictures of the two small rockets on the bottom and the top
 * screen. */
extern "C" void SetOrbulonBoosterAnimations(OrbulonStage *stage, int target_02000c50, int sub) {
  SetSpriteAnimationIfChanged(stage->boosters[0].image, sub);
  SetSpriteAnimationIfChanged(stage->boosters[1].image, sub);
  SetSpriteAnimationIfChanged(stage->boosters[2].image, target_02000c50);
  SetSpriteAnimationIfChanged(stage->boosters[3].image, target_02000c50);
}

/* Hooks this stage has nothing to do for. */
extern "C" void OrbulonStage_WhilePaused(void) {
}

extern "C" void OrbulonStage_OnResume(void) {
}

/* The empty onPause of the play scene itself, in this overlay's copy of the
 * scene's vtable; the stage has its own. */
extern "C" void PlayStage_OnPause_ov024(void) {
}
