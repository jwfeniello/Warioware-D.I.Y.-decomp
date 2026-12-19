/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnSpeedUp ov023_021eadc0_usa_StartStageParadeTracks
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define SetTrackTempoAndPitch target_021e42ec
#define _s32_div_f target_020b3f68
#define gPlayMaxLives target_021a2c44
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

extern "C" {
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, short),
    PlaySoundIfEnabled(void *, int), PlaySoundEffect(void *, int),
    SetTrackTempoAndPitch(void *, void *), ClearMotion(void *),
    // x and y are short here
    PushShownMotionKeyframe(void *, unsigned short frame, short animation, short x, short y, int curve);
int _s32_div_f(int, int);
}

// "SPEED UP": three dogs run across the screen, then the caption flies in
// from the right, stops in the middle and leaves at the left, with three
// darker copies a tick behind each other.
extern "C" void AshleyStage_OnSpeedUp(AshleyStage *stage) {
  PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_SPEED_UP);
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
  SetControlVisibility(&stage->extras[0], 1);
  ClearMotion(stage->extras[0].motion);
  PushShownMotionKeyframe(stage->extras[0].motion, STAGE_TEMPO_FRAMES(0), -1, 304, 131,
                          MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[0].motion, STAGE_TEMPO_FRAMES(1), ASHLEY_MAIN_DOG,
                          304, 131, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[0].motion, STAGE_TEMPO_FRAMES(120), ASHLEY_MAIN_DOG,
                          -180, 131, MOTION_CURVE_LINEAR);
  SPRITE_MOTION_ONCE(&stage->extras[0]);
  stage->extras[1].x = 0;
  stage->extras[1].y = 0;
  SetControlVisibility(&stage->extras[1], 1);
  ClearMotion(stage->extras[1].motion);
  PushShownMotionKeyframe(stage->extras[1].motion, STAGE_TEMPO_FRAMES(0), -1, 436, 139,
                          MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[1].motion, STAGE_TEMPO_FRAMES(4), ASHLEY_MAIN_DOG,
                          436, 139, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[1].motion, STAGE_TEMPO_FRAMES(120), ASHLEY_MAIN_DOG,
                          -48, 139, MOTION_CURVE_LINEAR);
  SPRITE_MOTION_ONCE(&stage->extras[1]);
  stage->extras[2].x = 0;
  stage->extras[2].y = 0;
  SetControlVisibility(&stage->extras[2], 1);
  ClearMotion(stage->extras[2].motion);
  PushShownMotionKeyframe(stage->extras[2].motion, STAGE_TEMPO_FRAMES(0), -1, 375, 149,
                          MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[2].motion, STAGE_TEMPO_FRAMES(2), ASHLEY_MAIN_DOG,
                          375, 149, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[2].motion, STAGE_TEMPO_FRAMES(120), ASHLEY_MAIN_DOG,
                          -109, 149, MOTION_CURVE_LINEAR);
  SPRITE_MOTION_ONCE(&stage->extras[2]);
  stage->caption.x = 0;
  stage->caption.y = 0;
  SetControlVisibility(&stage->caption, 1);
  ClearMotion(stage->caption.motion);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(0), ASHLEY_MAIN_SPEED_UP,
                          384, 97, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(60), ASHLEY_MAIN_SPEED_UP,
                          384, 97, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(108), ASHLEY_MAIN_SPEED_UP,
                          128, 97, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(200), ASHLEY_MAIN_SPEED_UP,
                          128, 97, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(230), ASHLEY_MAIN_SPEED_UP,
                          -128, 97, MOTION_CURVE_EASE_IN);

  SPRITE_MOTION_ONCE(&stage->caption);
  for (int i = 0; i < 3; i++) {
    stage->captionTrail[i].x = 0;
    stage->captionTrail[i].y = 0;
    SceneSprite *copy = &stage->captionTrail[i];
    SetControlVisibility(copy, 1);
    ClearMotion(copy->motion);
    PushShownMotionKeyframe(copy->motion, STAGE_TEMPO_FRAMES(0),
                            (short)(i + ASHLEY_MAIN_SPEED_UP_TRAIL), 384, 97, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(copy->motion, STAGE_TEMPO_FRAMES(i + 60),
                            (short)(i + ASHLEY_MAIN_SPEED_UP_TRAIL), 384, 97, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(copy->motion, STAGE_TEMPO_FRAMES(i + 108),
                            (short)(i + ASHLEY_MAIN_SPEED_UP_TRAIL), 128, 97, MOTION_CURVE_EASE_IN);
    PushShownMotionKeyframe(copy->motion, STAGE_TEMPO_FRAMES(i + 200),
                            (short)(i + ASHLEY_MAIN_SPEED_UP_TRAIL), 128, 97, MOTION_CURVE_EASE_IN);
    PushShownMotionKeyframe(copy->motion, STAGE_TEMPO_FRAMES(i + 230),
                            (short)(i + ASHLEY_MAIN_SPEED_UP_TRAIL), -128, 97, MOTION_CURVE_EASE_IN);
    SPRITE_MOTION_ONCE(copy);
  }
  PlaySoundEffect(stage->sound, ASHLEY_SOUND_DOGS);
  SetTrackTempoAndPitch(stage, stage->sound);
}
