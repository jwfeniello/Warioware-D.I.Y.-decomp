/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_OnWonLife ov022_021e9e7c_usa_SetSceneMotionTracks
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearMotion target_0200d814
#define _s32_div_f target_020b3f68
#define gPlayTempo target_020c0b70
#define gPlayMaxLives target_021a2c44
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"
#include "generated/scene_motion_tracks.h"

extern "C" {
void SetSpriteAnimationIndex(SpriteImage *, int);
}

/* Adds a keyframe at `time` / PLAY_TEMPO_BASE ticks. */
#define HAIR_KEY(time, x, y, curve) \
  PushShownMotionKeyframe((u8 *)&stage->hair.motion, SCENE_MOTION_TIME(time), JIMMY_SEQUENCE_HAIR, x, y, curve)
#define BANNER_KEY(time, x) \
  PushShownMotionKeyframe((u8 *)&stage->banner.motion, SCENE_MOTION_TIME(time), JIMMY_SEQUENCE_1UP, x, 80, \
                          MOTION_CURVE_LINEAR)

/* Hook onWonLife: a life comes back. Places the note that was lost (it is
 * blank until updateWonLifeOutro lets it appear), lets the afro drop in
 * from above the top screen, leave and land on Jimmy's head, and slides
 * "1-Up" through the bottom screen. */
extern "C" void JimmyTStage_OnWonLife(JimmyTStage *stage) {
  for (int i = 0; i < JIMMY_NOTES; ++i) {
    SetControlVisibility((u8 *)&stage->lifeNotes[i], (i < gPlayMaxLives));
  }
  StageSprite *note = &stage->lifeNotes[stage->play.lives];
  SetSpriteAnimationIndex(&note->image, JIMMY_SEQUENCE_NONE);
  int index = stage->play.lives;
  StageSprite *notes = stage->lifeNotes;
  notes[index].x = index * 43 + 64;
  notes[index].y = 120;
  stage->hair.x = 0;
  stage->hair.y = 0;
  ClearMotion((u8 *)&stage->hair.motion);
  /* Time 0, as a division the compiler must not fold. */
  PushShownMotionKeyframe((u8 *)&stage->hair.motion, (unsigned short)(_s32_div_f(0, gPlayTempo)),
                          JIMMY_SEQUENCE_HAIR, -128, -64, MOTION_CURVE_HOLD);
  HAIR_KEY(1680, -128, -64, MOTION_CURVE_HOLD);
  HAIR_KEY(1800, 128, 52, MOTION_CURVE_EASE_OUT);   /* tick 15: on his head */
  HAIR_KEY(2400, 128, -64, MOTION_CURVE_EASE_OUT);  /* tick 20: up and away */
  HAIR_KEY(5400, 128, -64, MOTION_CURVE_EASE_IN);
  HAIR_KEY(6240, 128, 56, MOTION_CURVE_EASE_IN);    /* tick 52: back down */
  HAIR_KEY(7080, 128, 56, MOTION_CURVE_EASE_IN);
  HAIR_KEY(7200, 128, 52, MOTION_CURVE_EASE_IN);
  HAIR_KEY(10800, 128, 52, MOTION_CURVE_HOLD);      /* tick 90 */
  HAIR_KEY(14400, -128, -64, MOTION_CURVE_HOLD);
  stage->hair.motion.control.loop = 0;
  SetControlVisibility((u8 *)&stage->hair, 1);
  stage->banner.x = 0;
  stage->banner.y = 0;
  ClearMotion((u8 *)&stage->banner.motion);
  PushShownMotionKeyframe((u8 *)&stage->banner.motion, (unsigned short)(_s32_div_f(0, gPlayTempo)),
                          JIMMY_SEQUENCE_1UP, 360, 80, MOTION_CURVE_LINEAR);
  BANNER_KEY(1800, 128);
  BANNER_KEY(10920, 128);
  BANNER_KEY(12600, -104);
  stage->banner.motion.control.loop = 0;
  SetControlVisibility((u8 *)&stage->banner, 1);
}
