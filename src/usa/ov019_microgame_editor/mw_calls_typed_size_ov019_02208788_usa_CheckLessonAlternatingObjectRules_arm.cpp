/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckLessonWinTwoPatterns ov019_02208788_usa_CheckLessonAlternatingObjectRules
#define ReadRuleBits target_0202d690
#define MemClear target_020b68d0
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

extern "C" void MemClear(u8 *, unsigned);

// Lesson check: one win-condition group needs objects 1 and 2 on and 3 off,
// and another needs 1 and 3 on and 2 off.
extern "C" int CheckLessonWinTwoPatterns() {
  int row;
  int i;
  SavedRules *script;
  u8 found[2];
  u8 on[15], off[15];
  script = (SavedRules *)(EDITED_GAME + GAME_RULES);
  MemClear(found, 2);
  row = 0;
  for (; row < 6; ++row) {
    for (int k = 0; k < 15; ++k) {
      on[k] = 0;
      off[k] = 0;
    }
    u8 *line = &script->winConditions[row].conditions[0].bits;
    for (i = 0; i < 6; ++i) {
      u8 *rule = line + i;  // kind: bits 0-3, object: bits 4-7
      unsigned kind = ReadRuleBits(rule, 0, 4);
      if (kind == WIN_NONE)
        break;
      if (kind == WIN_SWITCH_ON) {
        on[ReadRuleBits(rule, 4, 4)] = 1;
      } else if (kind == WIN_SWITCH_OFF)
        off[ReadRuleBits(line + i, 4, 4)] = 1;
    }
    if (on[0] && !off[0] && on[1] && !off[1] && !on[2] &&
        off[2])
      found[0] = 1;
    if (on[0] && !off[0] && !on[1] && off[1] && on[2] &&
        !off[2])
      found[1] = 1;
  }
  return found[0] && found[1];
}
