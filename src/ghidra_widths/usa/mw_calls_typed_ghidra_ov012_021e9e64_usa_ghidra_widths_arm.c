/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMakerObjectLocked ov012_021e9e64_usa_ghidra_widths
#define gEditLock target_021a2c24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int uint;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern int gEditLock;
extern u8 gSaveManagerHigh[];

/* Returns whether object `object` is locked: never with MAKER_EDIT_FREE or
 * MAKER_EDIT_3, always with MAKER_EDIT_READ_ONLY, otherwise (2, lesson)
 * when its lock byte in the game is set. */
int IsMakerObjectLocked(MicrogameMaker *scene, int object)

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
  return (uint)(*(u8 *)((*(int *)(gSaveManagerHigh + MAKER_GAME_OFFSET)) + object + MAKER_LOCK_OBJECTS) != 0);
}
