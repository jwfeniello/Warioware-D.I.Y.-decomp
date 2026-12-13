/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePreviewTimeDisplay ov019_021e9c3c_usa_backend
#define _s32_div_f target_020b3f68
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/microgame_editor.h"

/* The runtime division helper: the quotient is the low word. It stays a
 * call because the names block maps it to its retail address. */
extern u64 _s32_div_f();
extern u8 gSaveManagerHigh[];

/* The game being edited (data_021cad24 + 0xB2C, CurrentGame). */
#define EDITED_GAME (*(s32 *)(gSaveManagerHigh + 0xb2c))
#define GAME_LENGTH_LONG 1
/* The time marker of the preview. */
#define TIME_MARKER controls6488[3]

/* Moves the time marker along with the preview: its originX becomes the
 * ticks played (runtime.time, 20.12) x 12/15, or x 6/15 for a long game,
 * rounded towards zero to whole pixels. */
void UpdatePreviewTimeDisplay(MicrogameEditor *editor)

{
  int scaled;
  u64 quotient;

  if (*(char *)(EDITED_GAME + GAME_LENGTH_SETTING) == GAME_LENGTH_LONG) {
    quotient = _s32_div_f(editor->runtime.time * 6,0xf);
    scaled = (int)quotient;
  }
  else {
    quotient = _s32_div_f(editor->runtime.time * 0xc,0xf);
    scaled = (int)quotient;
  }
  editor->TIME_MARKER.originX = (short)(scaled / 0x1000);
  return;
}
