/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckLessonWinOneEachOn ov019_02208520_usa_CheckLessonExclusiveObjectRules
#define ReadRuleBits target_0202d690
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/microgame.h"

#define AppState gSaveManagerHigh
extern "C" {
extern u8 AppState[];
unsigned ReadRuleBits(u8 *record, int bit, int width);
}
// The microgame being edited.
#define EDITED_GAME (*(u8 **)(AppState + 0xb2c))

// Lesson check: three win-condition groups each need exactly one of
// objects 1, 2 and 3 switched on (one group per object).
extern "C" int CheckLessonWinOneEachOn() {
  u8 on[15], seen[15];
  int row = 0;
  int i = 0;
  SavedRules *script = (SavedRules *)(EDITED_GAME + GAME_RULES);
  for (int k = 0; k < 15; ++k)
    seen[k] = 0;
  for (row = 0; row < 6; ++row) {
    for (int k = 0; k < 15; ++k) {
      on[k] = 0;
    }
    i = 0;
    u8 *line = &script->winConditions[row].conditions[0].bits;
    for (i = 0; i < 6; ++i) {
      u8 *rule = line + i;  // kind: bits 0-3, object: bits 4-7
      unsigned kind = ReadRuleBits(rule, 0, 4);
      if (kind == WIN_NONE)
        break;
      if (kind == WIN_SWITCH_ON) {
        on[ReadRuleBits(rule, 4, 4)] = 1;
      }
    }
    if (on[0] && !on[1] && !on[2])
      seen[0] = 1;
    if (!on[0] && on[1] && !on[2])
      seen[1] = 1;
    if (!on[0] && !on[1] && on[2])
      seen[2] = 1;
  }
  return seen[0] && seen[1] && seen[2];
}
