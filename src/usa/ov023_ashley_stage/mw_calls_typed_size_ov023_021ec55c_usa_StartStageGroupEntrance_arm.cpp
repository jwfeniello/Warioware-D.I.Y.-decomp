/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnGameOver ov023_021ec55c_usa_StartStageGroupEntrance
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundIfEnabled target_02005b84
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// Game over: it was all a film. The light goes on and the crew, ghosts with
// pumpkin heads, comes into the picture: the director from the right, the
// microphone and the camera from the left, and the clapperboard "THE END"
// (on the top screen). "GAME OVER" rises from below.
extern "C" void AshleyStage_OnGameOver(AshleyStage *stage) {
  SetControlVisibility(&stage->play.stepList, 1);
  stage->red.x = ASHLEY_RED_X;
  stage->red.y = ASHLEY_RED_Y;
  SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
  SetControlVisibility(&stage->red, 1);
  SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_NONE);
  stage->ashleyHead.x = 123;
  stage->ashleyHead.y = 70;
  stage->extras[0].x = 0;
  stage->extras[0].y = 0;
  SetControlVisibility(&stage->extras[0], 1);
  ClearMotion(stage->extras[0].motion);
  PushShownMotionKeyframe(stage->extras[0].motion, STAGE_TEMPO_FRAMES(0), -1, -64, -64,
                          MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(stage->extras[0].motion, STAGE_TEMPO_FRAMES(60), ASHLEY_MAIN_DIRECTOR,
                          280, 100, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[0].motion, STAGE_TEMPO_FRAMES(75), ASHLEY_MAIN_DIRECTOR,
                          221, 112, MOTION_CURVE_LINEAR);
  SPRITE_MOTION_ONCE(&stage->extras[0]);
  stage->extras[1].x = 0;
  stage->extras[1].y = 0;
  SetControlVisibility(&stage->extras[1], 1);
  ClearMotion(stage->extras[1].motion);
  PushShownMotionKeyframe(stage->extras[1].motion, STAGE_TEMPO_FRAMES(0), -1, -64, -64,
                          MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(stage->extras[1].motion, STAGE_TEMPO_FRAMES(60), ASHLEY_MAIN_SOUND_MAN,
                          -32, 16, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[1].motion, STAGE_TEMPO_FRAMES(75), ASHLEY_MAIN_SOUND_MAN,
                          41, 43, MOTION_CURVE_LINEAR);
  SPRITE_MOTION_ONCE(&stage->extras[1]);
  stage->extras[2].x = 0;
  stage->extras[2].y = 0;
  SetControlVisibility(&stage->extras[2], 1);
  ClearMotion(stage->extras[2].motion);
  PushShownMotionKeyframe(stage->extras[2].motion, STAGE_TEMPO_FRAMES(0), -1, -64, -64,
                          MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(stage->extras[2].motion, STAGE_TEMPO_FRAMES(60), ASHLEY_MAIN_CAMERA_MAN,
                          -30, 180, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[2].motion, STAGE_TEMPO_FRAMES(75), ASHLEY_MAIN_CAMERA_MAN,
                          43, 140, MOTION_CURVE_LINEAR);
  SPRITE_MOTION_ONCE(&stage->extras[2]);
  stage->extras[3].x = 0;
  stage->extras[3].y = 0;
  SetControlVisibility(&stage->extras[3], 1);
  ClearMotion(stage->extras[3].motion);
  PushShownMotionKeyframe(stage->extras[3].motion, STAGE_TEMPO_FRAMES(0), -1, -64, -64,
                          MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(stage->extras[3].motion, STAGE_TEMPO_FRAMES(60), ASHLEY_SUB_THE_END,
                          280, 128, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->extras[3].motion, STAGE_TEMPO_FRAMES(75), ASHLEY_SUB_THE_END,
                          135, 111, MOTION_CURVE_LINEAR);
  SPRITE_MOTION_ONCE(&stage->extras[3]);
  stage->extras[3].target = SPRITE_TOP_SCREEN;
  stage->caption.x = 0;
  stage->caption.y = 0;
  SetControlVisibility(&stage->caption, 1);
  ClearMotion(stage->caption.motion);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(0), ASHLEY_MAIN_GAME_OVER,
                          -64, -64, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(130), ASHLEY_MAIN_GAME_OVER,
                          123, 240, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(stage->caption.motion, STAGE_TEMPO_FRAMES(150), ASHLEY_MAIN_GAME_OVER,
                          123, 97, MOTION_CURVE_LINEAR);
  SPRITE_MOTION_ONCE(&stage->caption);
  PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_GAME_OVER);
}
