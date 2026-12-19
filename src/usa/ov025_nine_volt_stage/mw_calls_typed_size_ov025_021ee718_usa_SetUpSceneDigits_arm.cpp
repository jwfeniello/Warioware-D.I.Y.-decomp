/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnScoreScreen ov025_021ee718_usa_SetUpSceneDigits
#define SetSpriteAnimationIndex target_0200aa2c
#define CopyTilemapRectangle target_0200906c
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define AddDisplayChild target_02010eb0
#define PlaySoundIfEnabled target_02005b84
#define gPlayHighScores target_021a2c6c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
void SetSpriteAnimParams(StageSprite *sprite, int cells, int animations, int firstTile),
    SetControlVisibility(StageSprite *sprite, int visible),
    SetSpriteAnimationIndex(SpriteImage *image, short animation),
    AddDisplayChild(PlayList *list, StageSprite *sprite),
    CopyTilemapRectangle(BgLayer *target, int x, int y, int width, int height, BgLayer *source,
                         int sourceX, int sourceY),
    PlaySoundIfEnabled(unsigned char *player, int sound);
}

/* onScoreScreen (slot 72): the street that leads back to the title board,
 * with the best score after "TOP-" at its far end
 * (NineVoltStage_UpdateScoreScreen scrolls there), and the result music. */
extern "C" void NineVoltStage_OnScoreScreen(NineVoltStage *stage) {
  unsigned short best = gPlayHighScores ? *gPlayHighScores : 0;
  for (int i = 0; i < NINE_VOLT_DIGITS; i++) {
    SetSpriteAnimParams(&stage->topScoreDigits[i], stage->mainSprites.cells,
                        stage->mainSprites.animations, 0);
    stage->topScoreDigits[i].target = STAGE_MAIN_OBJ;
    stage->topScoreDigits[i].x = 512 + (14 + 8 * i);
    stage->topScoreDigits[i].y = 92;
    SetControlVisibility(&stage->topScoreDigits[i], 1);
  }
  SetSpriteAnimationIndex(stage->topScoreDigits[0].image,
                          (short)(NINE_VOLT_ANIM_SMALL_DIGIT + best / 100 % 10));
  SetSpriteAnimationIndex(stage->topScoreDigits[1].image,
                          (short)(NINE_VOLT_ANIM_SMALL_DIGIT + best / 10 % 10));
  SetSpriteAnimationIndex(stage->topScoreDigits[2].image,
                          (short)(NINE_VOLT_ANIM_SMALL_DIGIT + best / 1 % 10));
  for (int i = 0; i < NINE_VOLT_DIGITS; i++)
    AddDisplayChild(&stage->play.stepList, &stage->topScoreDigits[i]);
  CopyTilemapRectangle(&gMainBg1, 0, 0, 64, 24, &stage->scoreStreetMain, 0, 0);
  CopyTilemapRectangle(&gSubBg1, 0, 0, 64, 24, &stage->scoreStreetSub, 0, 0);
  PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_RESULT);
}
