/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnWonLife ov021_021e9fe0_usa_SetSceneSpriteEntrance
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaceDisplayObject target_0200ef44
#define SetControlVisibility target_0200ea20
#define MoveDisplayObjectTo target_0200f084
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
void SetSpriteAnimationIndex(SpriteImage *, int);
void PlaceDisplayObject(StageSprite *, int, int), SetControlVisibility(StageSprite *, int),
    MoveDisplayObjectTo(StageSprite *, int, int, unsigned short, int);
}

/* Hook onWonLife: everything onWon does, the torch of the life won back
 * catches fire, and the "1-UP!" banner slides in from the right. */
extern "C" void MonaStage_OnWonLife(MonaStage *stage) {
  ((MicrogamePlayScene *)stage)->onWon();
  gStageDisplay.main.priority[0] = 0;
  gStageDisplay.main.priority[1] = 1;
  gStageDisplay.main.priority[2] = 2;
  stage->corridorEnd.image.attributes =
      (stage->corridorEnd.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1);
  int index = stage->play.lives;
  stage->torches[index].x = 59 + index * 46;
  stage->torches[index].y = 121;
  StageSprite *torch = MONA_TORCH(stage) + index;
  SetSpriteAnimationIndex(&torch->image, MONA_SEQUENCE_TORCH_LIT);
  STAGE_SPRITE_SPEED(torch) = PLAY_TICKS_PER_FRAME(gPlayTempo);
  int duration = STAGE_FRAMES(24);
  SetSpriteAnimationIndex(&stage->banner.image, MONA_SEQUENCE_1UP);
  PlaceDisplayObject(&stage->banner, 384, 90);
  SetControlVisibility(&stage->banner, 1);
  MoveDisplayObjectTo(&stage->banner, 128, 90, (unsigned short)duration, MOTION_CURVE_EASE_OUT);
  stage->banner.image.attributes =
      (stage->banner.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1);
  stage->bannerLeaving = 0;
}
