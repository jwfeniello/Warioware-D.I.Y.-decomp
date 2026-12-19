/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnWonLife ov023_021ea784_usa_StartStageKeyframeTrack
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define gPlayMaxLives target_021a2c44
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// The boss game is won and a life comes back: "1-UP" rises from below the
// screen, stays and leaves at the top.
extern "C" void AshleyStage_OnWonLife(AshleyStage *stage) {
  for (int i = 0; i < STAGE_SCORE_DIGITS; i++)
    SetControlVisibility(&stage->scoreDigits[i], 1);
  for (int i = 0; i < STAGE_MAX_LIVES; i++)
    SetControlVisibility(&stage->books[i], i < gPlayMaxLives);
  stage->red.x = ASHLEY_RED_X;
  stage->red.y = ASHLEY_RED_Y;
  SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
  SetControlVisibility(&stage->red, 1);
  ShowAshleySceneryStep(stage, 0, gAshleyWonLifeScenery, ASHLEY_WON_LIFE_STEPS);
  ShowAshleyFigureStep(stage, 0, gAshleyWonLifeFigure, ASHLEY_WON_LIFE_STEPS);
  STAGE_SET_BG_PRIORITIES();
  stage->caption.x = 0;
  stage->caption.y = 0;
  SetControlVisibility(&stage->caption, 1);
  ClearMotion(stage->caption.motion);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(0), ASHLEY_MAIN_ONE_UP,
                          130, 256, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(7), ASHLEY_MAIN_ONE_UP,
                          130, 256, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(20), ASHLEY_MAIN_ONE_UP,
                          130, 96, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(82), ASHLEY_MAIN_ONE_UP,
                          130, 96, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(105), ASHLEY_MAIN_ONE_UP,
                          130, -64, MOTION_CURVE_LINEAR);
  SPRITE_MOTION_ONCE(&stage->caption);
}
