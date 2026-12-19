/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTvStageScore ov026_021eb854_usa_UpdateStageScoreDigits
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define PlaceTvScoreDigits target_021eb9d0
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *sprite, int visible),
    SetSpriteAnimationIndex(SpriteImage *image, int animation), PlaceTvScoreDigits(TvStage *stage);
}

/* Shows a score (0-999) in the box on the top screen, or "Sample" when the
 * game is a sample. Called by showScore (slot 49). */
extern "C" void ShowTvStageScore(TvStage *stage, int score) {
  if (stage->isSample) {
    SetControlVisibility(&stage->scoreDigits[0], 1);
    SetControlVisibility(&stage->scoreDigits[1], 0);
    SetControlVisibility(&stage->scoreDigits[2], 0);
    short y = gTvScoreY[stage->style];
    stage->scoreDigits[0].x = 128;
    stage->scoreDigits[0].y = y;
    SetSpriteAnimationIndex(stage->scoreDigits[0].image, TV_SCORE_SAMPLE);
    return;
  }
  SetSpriteAnimationIndex(stage->scoreDigits[0].image,
                          (short)(score / 100 % 10 + gTvDigitZero[stage->style]));
  SetSpriteAnimationIndex(stage->scoreDigits[1].image,
                          (short)(score / 10 % 10 + gTvDigitZero[stage->style]));
  SetSpriteAnimationIndex(stage->scoreDigits[2].image,
                          (short)(score % 10 + gTvDigitZero[stage->style]));
  PlaceTvScoreDigits(stage);
}
