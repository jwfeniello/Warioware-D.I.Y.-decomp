#include "wwdiy/nine_volt_stage.h"

extern "C" {
int LinearInterpolate(int time, int start, int end, int from, int to);
void CopyTilemapRectangle(BgLayer *target, int x, int y, int width, int height, BgLayer *source,
                          int sourceX, int sourceY);
}

/* updateScoreScreen (slot 73): from tick 61 to 240 the street scrolls, once,
 * to the title board; block, score and best score move along with it. */
extern "C" void NineVoltStage_UpdateScoreScreen(NineVoltStage *stage, int time) {
  int tick = time >> 12;
  if (!stage->scoreScrollDone) {
    if (tick >= 61 && tick <= 240)
      stage->scroll = LinearInterpolate(tick, 61, 240, 0, NINE_VOLT_SCROLL_LENGTH << 12);
    else if (tick < 60)
      stage->scroll = 0;
    if (stage->scroll >= (NINE_VOLT_SCROLL_LENGTH << 12)) {
      stage->scroll = NINE_VOLT_SCROLL_LENGTH << 12;
      stage->scoreScrollDone = 1;
    }
  }
  if ((stage->scroll >> 12) > NINE_VOLT_SCROLL_WRAP) {
    gScreens[SCREEN_MAIN].bgScroll[1][0] = (stage->scroll >> 12) - NINE_VOLT_SCROLL_WRAP;
    gScreens[SCREEN_SUB].bgScroll[1][0] = (stage->scroll >> 12) - NINE_VOLT_SCROLL_WRAP;
    CopyTilemapRectangle(&gMainBg1, 0, 0, 48, 24, &stage->scoreStreetMain, 32, 0);
    CopyTilemapRectangle(&gSubBg1, 0, 0, 48, 24, &stage->scoreStreetSub, 32, 0);
  } else {
    gScreens[SCREEN_MAIN].bgScroll[1][0] = stage->scroll >> 12;
    gScreens[SCREEN_SUB].bgScroll[1][0] = stage->scroll >> 12;
  }
  stage->block.x = 124 - (stage->scroll >> 12);
  int x = 128 - (stage->scroll >> 12);
  for (int i = 0; i < NINE_VOLT_DIGITS; i++) {
    stage->scoreDigits[i].x = x - 16 + i * 16;
    stage->scoreDigits[i].y = 99;
  }
  for (int i = 0; i < NINE_VOLT_DIGITS; i++)
    stage->topScoreDigits[i].x = 512 + (14 + i * 8) - (stage->scroll >> 12);
}
