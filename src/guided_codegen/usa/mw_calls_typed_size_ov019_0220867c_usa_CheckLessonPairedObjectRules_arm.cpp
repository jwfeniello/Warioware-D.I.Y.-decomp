/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckLessonWinFirstOffSecondOn ov019_0220867c_usa_CheckLessonPairedObjectRules
/* NAMES END */
// Lesson check: some win-condition group needs object 1 off and object 2 on.
#include "wwdiy/microgame.h"

#define AppState target_021cad24
#define ReadRuleBits target_0202d690
extern "C" {
extern u8 AppState[];
unsigned ReadRuleBits(u8 *record, int bit, int width);
}
// The microgame being edited.
#define EDITED_GAME (*(u8 **)(AppState + 0xb2c))

extern "C" int CheckLessonWinFirstOffSecondOn() {
  SavedRules *script = (SavedRules *)(EDITED_GAME + GAME_RULES);
  int found = 0;
  u8 on[15], off[15];
  for (int row = 0; row < 6; ++row) {
    for (int k = 0; k < 15; ++k) {
      on[k] = 0;
      off[k] = 0;
    }
    int i = 0;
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
    if (!on[0] && off[0] && on[1] && !off[1])
      found = 1;
  }
  return found;
}
