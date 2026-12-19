/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnGameOver ov024_021ee330_usa_InitializeSceneSpritePositions
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetOrbulonLoosePartY target_021ef748
#define PlaySoundIfEnabled target_02005b84
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

// Game over: only the rocket's nose is left, with Orbulon looking up; the
// caption "GameOver" waits below the screen.
extern "C" void OrbulonStage_OnGameOver(OrbulonStage *stage) {
  SetControlVisibility(&stage->play.stepList, 1);
  SetControlVisibility(&stage->rocket, 0);
  SetSpriteAnimationIndex(stage->loosePart[0].image, ORBULON_PART_PINK_FALLS);
  SetSpriteAnimationIndex(stage->loosePart[1].image, ORBULON_PART_PINK_FALLS);
  SetControlVisibility(&stage->loosePart[0], 1);
  SetControlVisibility(&stage->loosePart[1], 1);
  stage->loosePartY = ORBULON_PIXELS(114);
  SetOrbulonLoosePartY(stage, stage->loosePartY >> 12);
  SetSpriteAnimationIndex(stage->caption.image, ORBULON_MAIN_CAPTION_GAME_OVER);
  stage->caption.x = 128;
  stage->caption.y = 288;
  SetControlVisibility(&stage->caption, 0);
  PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_GAME_OVER);
}
