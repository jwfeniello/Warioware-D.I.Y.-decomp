/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsNewRuleLocked ov019_022063dc_usa_backend
#define gEditLock target_021a2c24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
/* WarioWare D.I.Y., ARM946E-S. */
typedef int s32;
typedef unsigned int uint;
#include "wwdiy/microgame_editor.h"

extern u8 gEditLock[];  /* the edit permission (EDIT_SESSION_*) */
extern u8 gSaveManagerHigh[];

#define EDIT_SESSION (*(s32 *)gEditLock)
/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*(s32 *)(gSaveManagerHigh+0xb2c))

/* Returns 1 when a new rule may not be added, despite the name: 0 in a
 * free session, 1 in a read-only one or a lesson, otherwise whether the
 * game is locked (GAME_LOCKED). `editor` is not read. */
int IsNewRuleLocked(u8 *editor)

{
  if (EDIT_SESSION == EDIT_SESSION_FREE) {
    return 0;
  }
  if (EDIT_SESSION == EDIT_SESSION_READ_ONLY) {
    return 1;
  }
  if (EDIT_SESSION == EDIT_SESSION_LESSON) {
    return 1;
  }
  return (uint)(*(char *)(EDITED_GAME + GAME_LOCKED) != '\0');
}
