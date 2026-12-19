/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnWonLife ov024_021ecb6c_usa_PositionSceneSelectionActors
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define GetOrbulonRocketAnimation target_021ef6ec
#define ShowOrbulonOverlay target_021ef674
#define SetOrbulonLoosePartY target_021ef748
#define gPlayTempo target_020c0b70
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

extern "C" {
int _s32_div_f(int, int), GetOrbulonRocketAnimation(OrbulonStage *, int lives, int pose);
void SetSpriteAnimationIndex(void *, int), SetControlVisibility(void *, int),
    ShowOrbulonOverlay(OrbulonStage *, int), SetOrbulonLoosePartY(OrbulonStage *, int);
}

// The boss game is won and a life comes back: puts the new stage and its
// flame below the screens and the caption "1-Up" to the right
// (OrbulonStage_UpdateWonLifeOutro moves them); the sky is about to scroll
// 682 pixels.
extern "C" void OrbulonStage_OnWonLife(OrbulonStage *stage) {
  int scroll;
  int part;
  int i;

  SetSpriteAnimationIndex(stage->rocket.image,
                          GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                     ORBULON_POSE_STANDS));
  SPRITE_SPEED(&stage->rocket) = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
  SetControlVisibility(&stage->rocket, 1);
  scroll = stage->skyScroll;
  stage->skyScrollFrom = scroll;
  stage->skyScrollTo = scroll + ORBULON_PIXELS(682);
  ShowOrbulonOverlay(stage, 1);
  i = 0;
  do {
    SetControlVisibility(&stage->boosters[i], 1);
    i += 1;
  } while (i < 4);
  SetSpriteAnimationIndex(stage->caption.image, ORBULON_MAIN_CAPTION_ONE_UP);
  stage->caption.x = 384;
  stage->caption.y = 96;
  SetControlVisibility(&stage->caption, 0);
  SetSpriteAnimationIndex(stage->burst.image, ORBULON_SUB_NONE);
  stage->burst.x = 128;
  stage->burst.y = 110;
  SetControlVisibility(&stage->burst, 0);
  part = stage->play.lives - 1;
  if (part < 0) {
    part = 0;
  }
  if (part > STAGE_MAX_LIVES - 1) {
    part = STAGE_MAX_LIVES - 1;
  }
  SetSpriteAnimationIndex(stage->loosePart[0].image, gOrbulonLoosePartSub[part]);
  SetSpriteAnimationIndex(stage->loosePart[1].image, gOrbulonLoosePartMain[part]);
  SetControlVisibility(&stage->loosePart[0], 0);
  SetControlVisibility(&stage->loosePart[1], 0);
  stage->loosePartY = ORBULON_PIXELS(456);
  SetOrbulonLoosePartY(stage, stage->loosePartY >> 12);
  {
    short y = (short)((stage->loosePartY >> 12) - 192);
    stage->flames[0].x = 128;
    stage->flames[0].y = y;
  }
  SetSpriteAnimationIndex(stage->flames[0].image, ORBULON_FLAME_LONG);
  SetControlVisibility(&stage->flames[0], 1);
  STAGE_SET_BG_PRIORITIES();
}
