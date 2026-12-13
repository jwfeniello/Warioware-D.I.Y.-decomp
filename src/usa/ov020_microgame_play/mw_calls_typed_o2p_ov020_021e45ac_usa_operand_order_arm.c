/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePlayPaletteCycle ov020_021e45ac_usa_operand_order
#define _s32_div_f target_020b3f68_a2
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* Signed division: the quotient in the low word, the remainder in the
 * high word. */
extern u64 _s32_div_f(int, int);

/* data_ov020_021e761c: three rows of four colours the cycle steps through. */
#define gPaletteCycleColors target_021e761c
#define PALETTE_CYCLE_ROWS 3
#define PALETTE_CYCLE_COLORS 4
#define PALETTE_CYCLE_FIRST 0xF5      /* the OBJ palette entries 245-248 */
#define PALETTE_CYCLE_TICKS_SHIFT 2   /* a new row every 4 ticks */
extern unsigned short gPaletteCycleColors[PALETTE_CYCLE_ROWS][PALETTE_CYCLE_COLORS];

/* Adds `frameTime` to the scene's paletteCycleTime and copies the colour
 * row for that time (row (ticks / 4) % 3) into entries 245-248 of the main
 * and sub OBJ palettes. Called by the score screen steps with the frame
 * time of the scene's virtual base. */
void UpdatePlayPaletteCycle(MicrogamePlay *play, int frameTime)
{
  unsigned short color;
  int time;
  int i;
  u64 division;

  i = 0;
  time = play->paletteCycleTime + frameTime;
  play->paletteCycleTime = time;
  division = _s32_div_f(((time / PLAY_TICK) & 0xffffU) >> PALETTE_CYCLE_TICKS_SHIFT,
                        PALETTE_CYCLE_ROWS);
  do {
    color = gPaletteCycleColors[(int)(division >> 32)][i];
    int entry = i + PALETTE_CYCLE_FIRST;
    gPalettes[PALETTE_MAIN_OBJ].colors[entry] = color;
    i = i + 1;
    gPalettes[PALETTE_SUB_OBJ].colors[entry] = color;
  } while (i < PALETTE_CYCLE_COLORS);
}
