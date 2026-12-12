/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePromptPaletteCycle main_020378f8_usa_ghidra_stack
#define gPromptCycleColors target_020b7ef0
#define RuntimeU32Div target_020b4174
/* NAMES END */
#include "wwdiy/scene.h"

/* The run-time library's unsigned division: the quotient in the low word,
 * the remainder in the high word. Written as `%`, the call compiles
 * differently. */
extern unsigned long long RuntimeU32Div(unsigned int, unsigned int);
/* data_020b7ef0: the three colours colour 8 of BG palette row 13 cycles
 * through. */
extern unsigned short gPromptCycleColors[3];

#define CYCLE_COLOR (13 * 16 + 8)  /* BG palette row 13, colour 8 */
#define CYCLE_SHIFT 14             /* one colour per 4 ticks */
#define CYCLE_COLORS 3

/* Advances paletteCycleTime by `frameTime` (20.12 ticks) and sets colour 8
 * of BG palette row 13 (the prompt text and message bar palette) to colour
 * (ticks / 4) % 3 of data_020b7ef0, on the main screen when `engines` has
 * GRAPHICS_MAIN_ENGINE and on the sub screen when it has
 * GRAPHICS_SUB_ENGINE. */
void UpdatePromptPaletteCycle(SceneBase *scene, int engines, int frameTime)
{
  int time;
  unsigned long long division;

  time = scene->paletteCycleTime;
  scene->paletteCycleTime = time + frameTime;
  division = RuntimeU32Div((unsigned int)(time + frameTime) >> CYCLE_SHIFT, CYCLE_COLORS);
  time = (int)(division >> 32);  /* the remainder */
  if ((engines & GRAPHICS_MAIN_ENGINE) != 0) {
    gPalettes[PALETTE_MAIN_BG].colors[CYCLE_COLOR] = gPromptCycleColors[time];
  }
  if ((engines & GRAPHICS_SUB_ENGINE) == 0) {
    return;
  }
  gPalettes[PALETTE_SUB_BG].colors[CYCLE_COLOR] = gPromptCycleColors[time];
}
