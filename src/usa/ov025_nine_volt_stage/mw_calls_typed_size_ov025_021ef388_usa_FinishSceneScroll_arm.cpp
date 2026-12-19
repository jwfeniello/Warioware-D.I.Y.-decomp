/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_IsSessionIntroDone ov025_021ef388_usa_FinishSceneScroll
#define gScreens target_020c94f4
#define CopyTilemapRectangle target_0200906c
#define StartInterpolationReversed target_0200c558
#define PlaySoundEffect target_02005ba4
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
int StartInterpolationReversed(int time, int start, int end, int from, int to);
void PlaySoundEffect(unsigned char *handle, int sound);
void CopyTilemapRectangle(BgLayer *target, int x, int y, int width, int height, BgLayer *source,
                          int sourceX, int sourceY);
}

/* sessionIntroDone (slot 75): from tick 151 to 240 the street scrolls away
 * from the title board, with the message "GAME START!!", the best score and
 * the "GO!!" sign fixed to it. Done after 240 ticks. */
extern "C" int NineVoltStage_IsSessionIntroDone(NineVoltStage *stage, int time) {
  int tick = time >> 12;
  if (tick >= 151 && tick <= 240) {
    stage->scroll = StartInterpolationReversed(tick, 151, 240, 0, NINE_VOLT_SCROLL_LENGTH << 12);
    if (!stage->skateSoundPlayed) {
      PlaySoundEffect(stage->sound, NINE_VOLT_SOUND_SKATEBOARD);
      stage->skateSoundPlayed = 1;
    }
  }
  if ((stage->scroll >> 12) > NINE_VOLT_SCROLL_WRAP) {
    gScreens[SCREEN_MAIN].bgScroll[1][0] = (stage->scroll >> 12) - NINE_VOLT_SCROLL_WRAP;
    gScreens[SCREEN_SUB].bgScroll[1][0] = (stage->scroll >> 12) - NINE_VOLT_SCROLL_WRAP;
    CopyTilemapRectangle(&gMainBg1, 0, 0, 48, 24, &stage->introMain[NINE_VOLT_INTRO_TITLE], 32, 0);
    CopyTilemapRectangle(&gSubBg1, 0, 0, 48, 24, &stage->introSub[NINE_VOLT_INTRO_TITLE], 32, 0);
  } else {
    gScreens[SCREEN_MAIN].bgScroll[1][0] = stage->scroll >> 12;
    gScreens[SCREEN_SUB].bgScroll[1][0] = stage->scroll >> 12;
  }
  stage->message.x = 128 - (stage->scroll >> 12);
  stage->goSign.x = 512 - (stage->scroll >> 12);
  for (int i = 0; i < NINE_VOLT_DIGITS; i++)
    stage->topScoreDigits[i].x = 142 + 8 * i - (stage->scroll >> 12);
  return tick >= NINE_VOLT_SESSION_INTRO_TICKS;
}
