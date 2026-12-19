/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnLost ov024_021eca2c_usa_SetUpScenePositions
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define GetOrbulonRocketAnimation target_021ef6ec
#define SetOrbulonLoosePartY target_021ef748
#define SetSpriteAnimationIfChanged target_0200aa6c
#define ShowOrbulonOverlay target_021ef674
#define gPlayTempo target_020c0b70
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

extern "C" {
int GetOrbulonRocketAnimation(OrbulonStage *, int lives, int pose);
void SetSpriteAnimationIndex(void *, int), SetControlVisibility(void *, int),
    SetOrbulonLoosePartY(OrbulonStage *, int), SetSpriteAnimationIfChanged(void *, int),
    ShowOrbulonOverlay(OrbulonStage *, int);
}

// A lost game: the rocket still stands with all its stages (`lives` already
// counts without the lost one); picks the stage that will fall off
// (OrbulonStage_UpdateLostOutro), if any is left. The sky is about to
// scroll 170 pixels.
extern "C" void OrbulonStage_OnLost(OrbulonStage *stage) {
  SetSpriteAnimationIndex(stage->rocket.image,
                          GetOrbulonRocketAnimation(stage, stage->play.lives + 1,
                                                     ORBULON_POSE_STANDS));
  SPRITE_SPEED(&stage->rocket) = STAGE_TEMPO_SPEED(gPlayTempo);
  SetControlVisibility(&stage->rocket, 1);
  stage->skyScrollFrom = stage->skyScroll;
  stage->skyScrollTo = stage->skyScrollFrom + ORBULON_PIXELS(170);
  stage->loosePartY = ORBULON_PIXELS(114);
  SetOrbulonLoosePartY(stage, stage->loosePartY >> 12);
  if (stage->play.lives) {
    SetSpriteAnimationIndex(stage->loosePart[0].image, gOrbulonLoosePartSub[stage->play.lives]);
    SetSpriteAnimationIndex(stage->loosePart[1].image, gOrbulonLoosePartMain[stage->play.lives]);
  }
  SetControlVisibility(&stage->loosePart[0], 0);
  SetControlVisibility(&stage->loosePart[1], 0);
  SetSpriteAnimationIfChanged(stage->smokePuff.image, ORBULON_SUB_NONE);
  ShowOrbulonOverlay(stage, 1);
  STAGE_SET_BG_PRIORITIES();
  stage->fallSoundPlayed = 0;
}
