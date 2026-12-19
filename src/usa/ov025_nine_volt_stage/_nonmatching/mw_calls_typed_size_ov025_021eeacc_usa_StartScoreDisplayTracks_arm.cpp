/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_StartSessionIntro ov025_021eeacc_usa_StartScoreDisplayTracks
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define AddDisplayChild target_02010eb0
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearMotion target_0200d814
#define SetSpriteAnimParams target_020118bc
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define gPalettes target_021a0a6c
#define CopyTilemapRectangle target_0200906c
#define PushAnimationKeyframe target_0200d7bc
#define UpdateSpriteImageMatrix target_0200a90c
#define StopSoundEffect target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define gPlayHighScores target_021a2c6c
#define _s32_div_f target_020b3f68
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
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
void SetSpriteAnimParams(StageSprite *sprite, int cells, int animations, int firstTile);
void AddDisplayChild(PlayList *list, StageSprite *sprite);
void UpdateSpriteImageMatrix(SpriteImage *image);
int GetPaletteIndexForTarget(int target);
void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
void CopyTilemapRectangle(BgLayer *target, int x, int y, int width, int height, BgLayer *source,
                          int sourceX, int sourceY);
void SetSpriteAnimationIndex(SpriteImage *image, int animation);
void StopSoundEffect(unsigned char *player, int fadeFrames);
void PlaySoundIfEnabled(unsigned char *player, int sound);
}

/* Not byte-matched yet. */
/* onSessionStart (slot 74): the intro before a session starts over: the
 * second half of NineVoltStage_IsIntroDone, at the title board. The
 * skateboard rolls in, 9-Volt runs after it and leaps on; "GAME START!!", the
 * best score after "TOP-", and the lives filling up from "x00" to "x04". */
extern "C" void NineVoltStage_StartSessionIntro(NineVoltStage *stage) {
  int i;
  int n;
  unsigned short score;
  unsigned short best;
  StageSprite *digits;

  stage->scroll = 0;
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gNineVoltStreetPalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gNineVoltStreetPalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_OBJ)], gNineVoltObjPalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_OBJ)], gNineVoltObjPalette, 0);
  CopyTilemapRectangle(&gMainBg1, 0, 0, 64, 24, &stage->introMain[NINE_VOLT_INTRO_TITLE], 0, 0);
  CopyTilemapRectangle(&gSubBg1, 0, 0, 64, 24, &stage->introSub[NINE_VOLT_INTRO_TITLE], 0, 0);
  stage->nineVolt.x = 0;
  stage->nineVolt.y = 0;
  ClearMotion(&stage->nineVolt.motion);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_KEEP,
                          -32, -32, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(46), NINE_VOLT_ANIM_RUN,
                          -22, 127, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(85), NINE_VOLT_ANIM_RUN,
                          112, 127, MOTION_CURVE_LINEAR);
  PushAnimationKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(86), NINE_VOLT_ANIM_LEAP, 110,
                        125, MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_JUMP);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(100), NINE_VOLT_ANIM_LEAP,
                          115, 69, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(105), NINE_VOLT_ANIM_LEAP,
                          115, 69, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(115), NINE_VOLT_ANIM_LEAP,
                          120, 125, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(116), NINE_VOLT_ANIM_RIDE,
                          120, 125, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(135), NINE_VOLT_ANIM_RIDE,
                          120, 125, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(136), NINE_VOLT_ANIM_PUSH,
                          120, 125, MOTION_CURVE_EASE_IN);
  stage->nineVolt.motion.control.loop = 0;
  SetControlVisibility(&stage->nineVolt, 1);
  stage->board.x = 0;
  stage->board.y = 0;
  ClearMotion(&stage->board.motion);
  PushShownMotionKeyframe(&stage->board.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_BOARD, -22,
                          125, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->board.motion, NINE_VOLT_TICKS_CALL(30), NINE_VOLT_ANIM_BOARD, 120,
                          125, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->board.motion, NINE_VOLT_TICKS_CALL(116), NINE_VOLT_ANIM_KEEP, -32,
                          -32, MOTION_CURVE_HOLD);
  stage->board.motion.control.loop = 0;
  SetControlVisibility(&stage->board, 1);
  ClearMotion(&stage->message.motion);
  SetSpriteAnimationIndex(stage->message.image, NINE_VOLT_ANIM_GAME_START);
  stage->message.x = 128;
  stage->message.y = 60;
  UpdateSpriteImageMatrix(stage->message.image);
  SetControlVisibility(&stage->message, 1);
  n = 0;
  if (gPlayHighScores != 0) {
    best = *gPlayHighScores;
  } else {
    best = 0;
  }
  score = best;
  digits = stage->topScoreDigits;
  do {
    SetSpriteAnimParams(&digits[n], stage->mainSprites.cells, stage->mainSprites.animations, 0);
    stage->topScoreDigits[n].target = STAGE_MAIN_OBJ;
    stage->topScoreDigits[n].x = (short)((n * 8) + 142);
    stage->topScoreDigits[n].y = 92;
    SetControlVisibility(&digits[n], 1);
    n += 1;
  } while (n < NINE_VOLT_DIGITS);
  SetSpriteAnimationIndex(stage->topScoreDigits[0].image,
                          (short)(score / 100 % 10 + NINE_VOLT_ANIM_SMALL_DIGIT));
  SetSpriteAnimationIndex(stage->topScoreDigits[1].image,
                          (short)(score / 10 % 10 + NINE_VOLT_ANIM_SMALL_DIGIT));
  SetSpriteAnimationIndex(stage->topScoreDigits[2].image,
                          (short)(score % 10 + NINE_VOLT_ANIM_SMALL_DIGIT));
  ClearMotion(&stage->goSign.motion);
  SetSpriteAnimationIndex(stage->goSign.image, NINE_VOLT_SUB_GO);
  stage->goSign.x = 512;
  stage->goSign.y = 99;
  SetControlVisibility(&stage->goSign, 1);
  SetSpriteAnimParams(&stage->livesLabel, stage->subSprites.cells, stage->subSprites.animations, 0);
  stage->livesLabel.target = STAGE_SUB_OBJ;
  SetSpriteAnimationIndex(stage->livesLabel.image, NINE_VOLT_SUB_LIVES_FILL);
  stage->livesLabel.x = 120;
  stage->livesLabel.y = 20;
  SetControlVisibility(&stage->livesLabel, 1);
  SetSpriteAnimParams(&stage->nameLabel, stage->subSprites.cells, stage->subSprites.animations, 0);
  stage->nameLabel.target = STAGE_SUB_OBJ;
  SetSpriteAnimationIndex(stage->nameLabel.image, NINE_VOLT_SUB_NAME);
  stage->nameLabel.x = 48;
  stage->nameLabel.y = 20;
  SetControlVisibility(&stage->nameLabel, 1);
  SetSpriteAnimParams(&stage->livesIcon, stage->subSprites.cells, stage->subSprites.animations, 0);
  stage->livesIcon.target = STAGE_SUB_OBJ;
  SetSpriteAnimationIndex(stage->livesIcon.image, NINE_VOLT_SUB_HELMET);
  stage->livesIcon.x = 96;
  stage->livesIcon.y = 21;
  SetControlVisibility(&stage->livesIcon, 1);
  AddDisplayChild(&stage->play.list262C, &stage->message);
  AddDisplayChild(&stage->play.list262C, &stage->nineVolt);
  AddDisplayChild(&stage->play.list262C, &stage->board);
  AddDisplayChild(&stage->play.list262C, &stage->goSign);
  i = 0;
  do {
    AddDisplayChild(&stage->play.list262C, &stage->topScoreDigits[i]);
    i += 1;
  } while (i < NINE_VOLT_DIGITS);
  AddDisplayChild(&stage->play.list262C, &stage->livesLabel);
  AddDisplayChild(&stage->play.list262C, &stage->nameLabel);
  AddDisplayChild(&stage->play.list262C, &stage->livesIcon);
  stage->firstRound = 1;
  stage->skateSoundPlayed = 0;
  StopSoundEffect(stage->play.music, 16);
  PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_BRIDGE);
}
