/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsWinConditionsLocked ov019_02206698_usa_IsEditorModeAvailable
#define gEditLock target_021a2c24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/microgame_editor.h"
extern "C" {
extern int gEditLock;  /* the edit permission (EDIT_SESSION_*) */
extern u8 gSaveManagerHigh[];
}
/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))

/* The lock test of the win conditions: returns 1 (locked) in a read-only
 * session, and in a lesson unless the game allows win-condition edits
 * (GAME_LESSON_WIN_EDIT); 0 otherwise. */
extern "C" int IsWinConditionsLocked() {
  if (gEditLock == EDIT_SESSION_READ_ONLY)
    return 1;
  return gEditLock == EDIT_SESSION_LESSON && !EDITED_GAME[GAME_LESSON_WIN_EDIT];
}
