/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMicrogameObjectRules main_0202ff04_usa_CopyMicrogameObjectRules
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
#define CopyRuleEntries target_0202f5a8
#define WriteRuleBits target_0202d610
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern "C" {
int IsObjectRuleSlotUsed(u8 *, int, int), CountActiveMicrogameObjects(u8 *);
void CopyRuleEntries(u8 *, const u8 *),
    WriteRuleBits(u8 *, unsigned, unsigned, unsigned);
unsigned ReadRuleBits(const u8 *, int, int),
    ClampUnsigned_0202dcec(unsigned, unsigned, unsigned);
}
// A packed bit field clamped to 0..maximum, as the decoder reads it.
static inline unsigned ReadPackedField(const u8 *entry, int offset, int width,
                                       unsigned maximum) {
  return ClampUnsigned_0202dcec(ReadRuleBits(entry, offset, width), 0, maximum);
}

// Copies all six rules of object `src` to object `dst` (which must differ;
// `src` needs a start rule). Switch conditions of the copy that test `src`
// itself are pointed at `dst`. The new object goes to the front of the
// object order (GAME_OBJECT_ORDER). Returns 1 when copied.
extern "C" int CopyMicrogameObjectRules(u8 *game, int src, int dst) {
  if (src == dst)
    return 0;
  if (src < 0 || src >= MICROGAME_OBJECTS)
    return 0;
  if (dst < 0 || dst >= MICROGAME_OBJECTS)
    return 0;
  if (!IsObjectRuleSlotUsed(game, src, 0))
    return 0;
  int ruleIndex;
  int conditionIndex;
  u8 *source;
  u8 *dest;
  u8 *rule;
  source = game + GAME_RULES + src * GAME_RULES_PER_OBJECT;
  dest = game + GAME_RULES + dst * GAME_RULES_PER_OBJECT;
  for (ruleIndex = 0; ruleIndex < MICROGAME_RULES; ++ruleIndex) {
    rule = dest + ruleIndex * GAME_RULE_SIZE;
    CopyRuleEntries(rule, source + ruleIndex * GAME_RULE_SIZE);
    for (conditionIndex = 0; conditionIndex < MICROGAME_RULE_ITEMS; ++conditionIndex) {
      u8 *condition = rule + conditionIndex * GAME_CONDITION_SIZE;
      // bits 12-15 of a switch condition: the object tested
      if (ReadPackedField(condition, RULE_KIND_BIT, RULE_KIND_WIDTH, CONDITION_OUTCOME) ==
              CONDITION_SWITCH &&
          src == ReadPackedField(condition, 12, 4, 14))
        WriteRuleBits(condition, 12, 4, dst);
    }
  }
  // Move the other placed objects one place back (the count already
  // includes `dst`, which has its start rule now).
  for (int place = CountActiveMicrogameObjects(game) - 2; place >= 0; --place) {
    signed char value = *(signed char *)(game + place + GAME_OBJECT_ORDER);
    ((signed char *)(game + place + GAME_OBJECT_ORDER))[1] = value;
  }
  game[GAME_OBJECT_ORDER] = dst;
  return 1;
}
