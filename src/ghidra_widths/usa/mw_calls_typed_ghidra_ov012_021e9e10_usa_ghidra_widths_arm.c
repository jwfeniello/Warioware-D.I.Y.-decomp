/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMakerBackgroundLocked ov012_021e9e10_usa_ghidra_widths
#define gEditLock target_021a2c24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int uint;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern int gEditLock;
extern u8 gSaveManagerHigh[];

/* Returns whether the background is locked: never with MAKER_EDIT_FREE or
 * MAKER_EDIT_3, always with MAKER_EDIT_READ_ONLY, otherwise (2, lesson)
 * when its lock byte in the game is set. */
int IsMakerBackgroundLocked(MicrogameMaker *scene)

{
  if (gEditLock == MAKER_EDIT_FREE) {
    return 0;
  }
  if (gEditLock == MAKER_EDIT_READ_ONLY) {
    return 1;
  }
  if (gEditLock == MAKER_EDIT_3) {
    return 0;
  }
  return (uint)(*(u8 *)((*(int *)(gSaveManagerHigh + MAKER_GAME_OFFSET)) + MAKER_LOCK_BACKGROUND) != 0);
}
