/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopMicrogameDisplayEffects main_0203378c_usa_ast
#define SetControlVisibility target_0200ea20
#define SetWidgetListVisibility target_020116a4
#define LoadMicrogameDisplayPalettes target_02034480
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/microgame_play.h"
typedef int s32;
typedef short s16;
typedef signed char s8;

void SetControlVisibility(void *, s32);
void SetWidgetListVisibility(void *, s32);
void LoadMicrogameDisplayPalettes(MicrogameDisplay *);

/* Bits of the particle list's widget flags (+0x20). */
#define LIST_FLAG_80 0x80
#define LIST_FLAG_20 0x20

/* Display slot 3 (through CallSetSceneChildVisibility): ends every effect.
 * Gives every sprite the display's OBJ palette, stops the flash and the
 * shake (clearing the BG0 and BG3 x scroll and the sprites' shake offsets),
 * hides the particles, clears `frozen` and reloads the palettes. */
void StopMicrogameDisplayEffects(MicrogameDisplay *display)
{
  s32 i;
  s32 j;
  i = 0;
  do
  {
    display->sprites[i].palette = (s16) display->objPalette;
    i += 1;
  }
  while (i < MICROGAME_OBJECTS);
  j = 0;
  display->flashTime = 0;
  display->shakeTime = 0;
  gScreens[SCREEN_MAIN].bgScroll[0][0] = 0;
  gScreens[SCREEN_MAIN].bgScroll[3][0] = 0;
  do
  {
    /* DISPLAY_SHIFTED_BASE: display->sprites[j] compiles differently here */
    u8 *base = DISPLAY_SHIFTED_BASE(display, j);
    j += 1;
    DISPLAY_SHIFTED_SPRITE(base)->shakeX = 0;
  }
  while (j < MICROGAME_OBJECTS);
  if (display->particles != 0)
  {
    SetControlVisibility(display->particles, 0);
    SetWidgetListVisibility(display->particles, 0);
    display->particles[0x20] = (u8) (display->particles[0x20] | LIST_FLAG_80);
    display->particles[0x20] = (u8) (display->particles[0x20] & (~LIST_FLAG_20));
  }
  display->frozen = 0;
  LoadMicrogameDisplayPalettes(display);
}
