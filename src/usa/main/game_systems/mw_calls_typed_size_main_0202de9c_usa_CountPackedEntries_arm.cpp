/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountWinConditions main_0202de9c_usa_CountPackedEntries
#define ReadRuleBits target_0202d690
/* NAMES END */
#include "wwdiy/microgame.h"

extern "C" int ReadRuleBits(const u8 *, int, int);

// Counts the win conditions of a group (six one-byte entries), up to the
// first empty one.
extern "C" int CountWinConditions(const SavedWinConditionGroup *group) {
  int i;
  for (i = 0; i < 6; i++) {
    if (!ReadRuleBits(&group->conditions[i].bits, RULE_KIND_BIT, RULE_KIND_WIDTH))
      break;
  }
  return i;
}
