/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnBoss ov023_021eb554_usa_StartStageWaveTrack
#define PushShownMotionKeyframe target_0200d75c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define PlaySoundIfEnabled target_02005b84
#define gPlayMaxLives target_021a2c44
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// "BOSS STAGE": the caption flies in from the right, stops in the middle and
// leaves at the left. Prepares the ghost that AshleyStage_UpdateBoss moves.
extern "C" void AshleyStage_OnBoss(AshleyStage *stage) {
  PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_BOSS);
  for (int i = 0; i < gPlayMaxLives; i++)
    if (i < stage->play.lives) {
      SceneSprite *book = &stage->books[i];
      SetSpriteAnimationIndex(book->image, ASHLEY_SUB_BOOK);
    }
  stage->red.x = ASHLEY_RED_X;
  stage->red.y = ASHLEY_RED_Y;
  SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
  SetControlVisibility(&stage->red, 1);
  stage->extras[0].x = 0;
  stage->extras[0].y = 0;
  WIDGET_MOTION(&stage->extras[0])->x = 0;
  WIDGET_MOTION(&stage->extras[0])->y = 0;
  SetControlVisibility(&stage->extras[0], 0);
  ClearMotion(stage->extras[0].motion);
  SetSpriteAnimationIndex(stage->extras[0].image, ASHLEY_MAIN_GHOST);
  stage->caption.x = 0;
  stage->caption.y = 0;
  SetControlVisibility(&stage->caption, 1);
  ClearMotion(stage->caption.motion);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(0), ASHLEY_MAIN_BOSS_STAGE,
                          384, 97, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(32), ASHLEY_MAIN_BOSS_STAGE,
                          384, 97, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(108), ASHLEY_MAIN_BOSS_STAGE,
                          128, 97, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(200), ASHLEY_MAIN_BOSS_STAGE,
                          128, 97, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(230), ASHLEY_MAIN_BOSS_STAGE,
                          -128, 97, MOTION_CURVE_EASE_IN);
  SPRITE_MOTION_ONCE(&stage->caption);
}
