/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnRoundStart ov025_021ea85c_usa_StartCuedSpriteTrack
#define SetControlVisibility target_0200ea20
#define PushShownMotionKeyframe target_0200d75c
#define gScreens target_020c94f4
#define _s32_div_f target_020b3f68
#define ClearMotion target_0200d814
#define PushAnimationKeyframe target_0200d7bc
#define ShowNineVoltStreet target_021ef5d0
#define ShowNineVoltFirstStreet target_021ef734
#define SetSpriteAnimationIndex target_0200aa2c
#define StopSoundEffect target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *sprite, int visible);
int _s32_div_f(int, int);
void ClearMotion(WidgetMotion *motion);
void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, short animation, short x,
                             short y, int curve);
void PushAnimationKeyframe(WidgetMotion *motion, unsigned short time, int animation, int x, int y,
                           int curve, int flags, int sound);
void ShowNineVoltStreet(NineVoltStage *stage), ShowNineVoltFirstStreet(NineVoltStage *stage);
void SetSpriteAnimationIndex(SpriteImage *image, int animation);
void StopSoundEffect(unsigned char *player, int fadeFrames);
void PlaySoundIfEnabled(unsigned char *player, int sound);
}

/* onRoundStart (slot 47): 9-Volt pushes off and rides (the street scrolls in
 * NineVoltStage_UpdateRoundStart); from tick 105 on he jumps and hits the
 * block, at the moment the microgame opens out of it. The first street of a
 * session begins at the title board, with "GO!!" instead of a score and a
 * block. The lives blink at the session's tempo. */
extern "C" void NineVoltStage_OnRoundStart(NineVoltStage *stage) {
  int i;
  int j;

  i = 0;
  do {
    SetControlVisibility(&stage->scoreDigits[i], 1);
    i += 1;
  } while (i < NINE_VOLT_DIGITS);
  STAGE_IMAGE_SPEED(stage->livesLabel.image) = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
  SetControlVisibility(&stage->livesLabel, 0);
  SetControlVisibility(&stage->livesLabel, 1);
  stage->livesLabel.x = 120;
  stage->livesLabel.y = 20;
  SetControlVisibility(&stage->nameLabel, 1);
  SetControlVisibility(&stage->livesIcon, 1);
  SetControlVisibility(&stage->nineVolt, 1);
  if (stage->fromCastle == 0) {
    SetControlVisibility(&stage->block, 1);
  }
  SetControlVisibility(&stage->coinMain, 0);
  SetControlVisibility(&stage->coinSub, 0);
  SetControlVisibility(&stage->board, 0);
  SetControlVisibility(&stage->eyes, 0);
  SetControlVisibility(&stage->powerUp, 0);
  SetControlVisibility(&stage->message, 0);
  stage->nineVolt.x = 0;
  stage->nineVolt.y = 0;
  SetSpriteAnimationIndex(stage->nineVolt.image, NINE_VOLT_ANIM_PUSH);
  ClearMotion(&stage->nineVolt.motion);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_PUSH,
                          120, 125, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(24), NINE_VOLT_ANIM_PUSH,
                          120, 125, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(25), NINE_VOLT_ANIM_RIDE,
                          120, 125, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(104), NINE_VOLT_ANIM_RIDE,
                          120, 125, MOTION_CURVE_HOLD);
  PushAnimationKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(105), NINE_VOLT_ANIM_OLLIE,
                        118, 123, MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_JUMP);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(114), NINE_VOLT_ANIM_OLLIE,
                          118, 86, MOTION_CURVE_EASE_OUT);
  stage->nineVolt.motion.control.loop = 0;
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
  gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG1;
  if (stage->firstRound != 0) {
    ShowNineVoltFirstStreet(stage);
    SetControlVisibility(&stage->goSign, 1);
    SetControlVisibility(&stage->block, 0);
    j = 0;
    do {
      SetControlVisibility(&stage->scoreDigits[j], 0);
      j += 1;
    } while (j < NINE_VOLT_DIGITS);
  } else {
    ShowNineVoltStreet(stage);
    SetControlVisibility(&stage->goSign, 0);
  }
  stage->skateSoundPlayed = 0;
  stage->headSoundPlayed = 0;
  stage->scroll = 0;
  gScreens[SCREEN_MAIN].bgScroll[1][0] = 0;
  gScreens[SCREEN_SUB].bgScroll[1][0] = 0;
  STAGE_BG_PRIORITY(SCREEN_MAIN, 1) = 1;
  STAGE_BG_PRIORITY(SCREEN_MAIN, 2) = 1;
  STAGE_BG_PRIORITY(SCREEN_SUB, 1) = 1;
  STAGE_BG_PRIORITY(SCREEN_SUB, 2) = 1;
  StopSoundEffect(stage->play.music, 1);
  PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_NEXT);
}
