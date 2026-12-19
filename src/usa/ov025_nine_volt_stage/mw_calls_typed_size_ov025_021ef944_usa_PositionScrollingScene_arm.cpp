/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollNineVoltStreet ov025_021ef944_usa_PositionScrollingScene
#define CopyTilemapRectangle target_0200906c
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowNineVoltScore target_021ef538
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
void SetSpriteAnimationIndex(SpriteImage *image, int animation),
    SetControlVisibility(StageSprite *sprite, int visible),
    ShowNineVoltScore(NineVoltStage *stage, int score),
    CopyTilemapRectangle(BgLayer *target, int x, int y, int width, int height, BgLayer *source,
                         int sourceX, int sourceY);
}

/* Draws the street scrolled by `offset` (20.12) and moves the block, the
 * score and the "GO!!" sign with it. When the old block has left the screen
 * the next one comes in from the right, a "?" block again, with the new score
 * over it. In the first round there is none before that. */
extern "C" void ScrollNineVoltStreet(NineVoltStage *stage, int offset) {
  int x, scroll, scoreX, start, i;
  scroll = offset >> 12;
  if (scroll > NINE_VOLT_SCROLL_WRAP) {
    gScreens[SCREEN_MAIN].bgScroll[1][0] = scroll - NINE_VOLT_SCROLL_WRAP;
    gScreens[SCREEN_SUB].bgScroll[1][0] = scroll - NINE_VOLT_SCROLL_WRAP;
    if (stage->firstRound) {
      CopyTilemapRectangle(&gMainBg1, 0, 0, 48, 24, &stage->firstStreetMain, 32, 0);
      CopyTilemapRectangle(&gSubBg1, 0, 0, 48, 24, &stage->firstStreetSub, 32, 0);
    } else {
      CopyTilemapRectangle(&gMainBg1, 0, 0, 48, 24, &stage->streetMain, 32, 0);
      CopyTilemapRectangle(&gSubBg1, 0, 0, 48, 24, &stage->streetSub, 32, 0);
    }
  } else {
    gScreens[SCREEN_MAIN].bgScroll[1][0] = scroll;
    gScreens[SCREEN_SUB].bgScroll[1][0] = scroll;
    if (stage->firstRound) {
      CopyTilemapRectangle(&gMainBg1, 0, 0, 64, 24, &stage->firstStreetMain, 0, 0);
      CopyTilemapRectangle(&gSubBg1, 0, 0, 64, 24, &stage->firstStreetSub, 0, 0);
    } else {
      CopyTilemapRectangle(&gMainBg1, 0, 0, 64, 24, &stage->streetMain, 0, 0);
      CopyTilemapRectangle(&gSubBg1, 0, 0, 64, 24, &stage->streetSub, 0, 0);
    }
  }
  x = 124 - scroll;
  if (x < -32 || stage->firstRound) {
    x += NINE_VOLT_SCROLL_LENGTH;
    SetSpriteAnimationIndex(stage->block.image, NINE_VOLT_ANIM_BLOCK);
    if (stage->firstRound || stage->fromCastle)
      SetControlVisibility(&stage->block, 1);
  }
  stage->block.x = x;
  start = 128 - scroll;
  scoreX = start;
  if (scoreX < -32 || stage->firstRound) {
    scoreX += NINE_VOLT_SCROLL_LENGTH;
    int score = stage->play.gamesPlayed;
    if (score > PLAY_SHOWN_SCORE_MAX)
      score = PLAY_SHOWN_SCORE_MAX;
    ShowNineVoltScore(stage, score);
    if (stage->firstRound)
      for (i = 0; i < NINE_VOLT_DIGITS; i++)
        SetControlVisibility(&stage->scoreDigits[i], 1);
  }
  stage->goSign.x = start;
  stage->goSign.y = 99;
  for (i = 0; i < NINE_VOLT_DIGITS; i++) {
    stage->scoreDigits[i].x = scoreX - 16 + i * 16;
    stage->scoreDigits[i].y = 99;
  }
}
