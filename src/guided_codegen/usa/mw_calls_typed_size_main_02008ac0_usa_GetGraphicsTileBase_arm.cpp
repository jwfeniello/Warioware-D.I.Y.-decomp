/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGraphicsTileBase main_02008ac0_usa_GetGraphicsTileBase
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;

/* The character base of one BG of a screen, as an address offset. */
#define CHAR_BASE(screen, field) ((unsigned)gScreens[screen].field << BG_CHAR_BASE_SHIFT)

/* Returns the VRAM address of the characters of one target: a main or sub
 * BG (its character base from gScreens; main BGs also add the DISPCNT
 * character base), or the start of main or sub OBJ VRAM. 0 for anything
 * else. */
extern "C" u8 *GetGraphicsTileBase(unsigned target) {
  switch (target & GRAPHICS_ENGINE_MASK) {
  case GRAPHICS_MAIN_ENGINE:
    switch (target & GRAPHICS_KIND_MASK) {
    case GRAPHICS_BG: {
      unsigned offset =
          (((*(volatile unsigned *)REG_DISPCNT) & DISPCNT_CHAR_BASE_MASK) >> DISPCNT_CHAR_BASE_SHIFT) << 16;
      switch (target & GRAPHICS_BG_MASK) {
      case 0:
        return (u8 *)(VRAM_MAIN_BG + offset + CHAR_BASE(SCREEN_MAIN, bg0CharBase));
      case 1:
        return (u8 *)(VRAM_MAIN_BG + offset + CHAR_BASE(SCREEN_MAIN, bg1CharBase));
      case 2:
        return (u8 *)(VRAM_MAIN_BG + offset + CHAR_BASE(SCREEN_MAIN, unknown48));
      case 3:
        return (u8 *)(VRAM_MAIN_BG + offset + CHAR_BASE(SCREEN_MAIN, unknown60));
      }
      break;
    }
    case GRAPHICS_OBJ:
      return (u8 *)VRAM_MAIN_OBJ;
    }
    break;
  case GRAPHICS_SUB_ENGINE:
    switch (target & GRAPHICS_KIND_MASK) {
    case GRAPHICS_BG: {
      switch (target & GRAPHICS_BG_MASK) {
      case 0:
        return (u8 *)(VRAM_SUB_BG + CHAR_BASE(SCREEN_SUB, bg0CharBase));
      case 1:
        return (u8 *)(VRAM_SUB_BG + CHAR_BASE(SCREEN_SUB, bg1CharBase));
      case 2:
        return (u8 *)(VRAM_SUB_BG + CHAR_BASE(SCREEN_SUB, unknown48));
      case 3:
        return (u8 *)(VRAM_SUB_BG + CHAR_BASE(SCREEN_SUB, unknown60));
      }
      break;
    }
    case GRAPHICS_OBJ:
      return (u8 *)VRAM_SUB_OBJ;
    }
    break;
  }
  return 0;
}
