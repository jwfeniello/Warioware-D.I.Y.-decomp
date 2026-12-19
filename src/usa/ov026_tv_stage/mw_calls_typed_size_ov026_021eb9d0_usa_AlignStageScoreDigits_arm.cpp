/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceTvScoreDigits ov026_021eb9d0_usa_AlignStageScoreDigits
#define SetControlVisibility target_0200ea20
#define SetStageSpritePosition_ov026 target_021eb9c4
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *sprite, int visible);
void SetStageSpritePosition_ov026(StageSprite *sprite, short x, short y);
}

/* Shows and places the score's digits: centred and without leading zeros,
 * except on the mirror stage, whose slot machine always shows three. A sample
 * has the one sprite that says "Sample". */
extern "C" void PlaceTvScoreDigits(TvStage *stage) {
  if (stage->isSample) {
    SetControlVisibility(&stage->scoreDigits[0], 1);
    SetControlVisibility(&stage->scoreDigits[1], 0);
    SetControlVisibility(&stage->scoreDigits[2], 0);
    short y = gTvScoreY[stage->style];
    stage->scoreDigits[0].x = 128;
    stage->scoreDigits[0].y = y;
    return;
  }
  if (stage->style != TV_STYLE_MIRROR) {
    short shown = stage->scoreDigits[0].image->sequence;
    short zero = gTvDigitZero[stage->style];
    if (zero == shown) {
      SetControlVisibility(&stage->scoreDigits[0], 0);
      short shown = stage->scoreDigits[1].image->sequence;
      short zero = gTvDigitZero[stage->style];
      if (zero == shown) {
        SetControlVisibility(&stage->scoreDigits[1], 0);
        SetControlVisibility(&stage->scoreDigits[2], 1);
        {
          short y = gTvScoreY[stage->style], x = 128;
          stage->scoreDigits[2].x = x;
          stage->scoreDigits[2].y = y;
        }
        return;
      }
      SetControlVisibility(&stage->scoreDigits[1], 1);
      {
        short y = gTvScoreY[stage->style], x = 128 - gTvDigitSpacing[stage->style] / 2;
        stage->scoreDigits[1].x = x;
        stage->scoreDigits[1].y = y;
      }
      SetControlVisibility(&stage->scoreDigits[2], 1);
      {
        short y = gTvScoreY[stage->style], x = 128 + gTvDigitSpacing[stage->style] / 2;
        stage->scoreDigits[2].x = x;
        stage->scoreDigits[2].y = y;
      }
      return;
    }
    for (int i = 0; i < TV_SCORE_DIGITS; ++i) {
      StageSprite *digit = &stage->scoreDigits[i];
      int style = stage->style;
      short spacing = gTvDigitSpacing[style], y = gTvScoreY[style];
      SetStageSpritePosition_ov026(digit, (short)(spacing * (i - 1) + 128), y);
      SetControlVisibility(digit, 1);
    }
    return;
  }
  for (int i = 0; i < TV_SCORE_DIGITS; ++i) {
    StageSprite *digit = &stage->scoreDigits[i];
    int style = stage->style;
    short spacing = gTvDigitSpacing[style], y = gTvScoreY[style];
    SetStageSpritePosition_ov026(digit, (short)(spacing * (i - 1) + 128), y);
    SetControlVisibility(digit, 1);
  }
}
