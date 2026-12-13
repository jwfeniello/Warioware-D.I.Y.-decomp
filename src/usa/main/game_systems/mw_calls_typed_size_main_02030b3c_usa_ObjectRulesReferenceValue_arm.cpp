/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ObjectRulesUseArt main_02030b3c_usa_ObjectRulesReferenceValue
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define IsObjectSlotUsed target_02030964
#define CountRuleActions target_0202de40
#define ReadSignedRuleBits target_0202d6f8
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern "C" {
int IsObjectSlotUsed(u8 *, int), CountRuleActions(u8 *),
    ReadRuleBits(u8 *, int, int), ClampUnsigned_0202dcec(int, int, int),
    ReadSignedRuleBits(u8 *, int, int);
}
// Bits 4-11 and 12-19 of an animation condition or action: the mode
// (ANIMATION_IS_ART / play) and the art.
#define ANIMATION_MODE_BIT 4
#define ANIMATION_ART_BIT 12
#define ANIMATION_FIELD_WIDTH 8

// Returns 1 when a rule of object `obj` names its art `art`: an animation
// condition "art is `art`" or an action that plays it.
extern "C" int ObjectRulesUseArt(u8 *game, int obj, int art) {
  if (!IsObjectSlotUsed(game, obj))
    return 0;
  for (int rule = 0; rule < MICROGAME_RULES; rule++) {
    u8 *block = (game + GAME_RULES + obj * GAME_RULES_PER_OBJECT) + rule * GAME_RULE_SIZE;
    if (!CountRuleActions(block))
      continue;
    for (int i = 0; i < MICROGAME_RULE_ITEMS; i++) {
      u8 *record = block + 0 + i * GAME_CONDITION_SIZE;
      if (!ClampUnsigned_0202dcec(ReadRuleBits(record, RULE_KIND_BIT, RULE_KIND_WIDTH), 0,
                                  CONDITION_OUTCOME))
        break;
      if (ClampUnsigned_0202dcec(ReadRuleBits(record, RULE_KIND_BIT, RULE_KIND_WIDTH), 0,
                                 CONDITION_OUTCOME) == CONDITION_ANIMATION &&
          ClampUnsigned_0202dcec(ReadRuleBits(record, ANIMATION_MODE_BIT, ANIMATION_FIELD_WIDTH),
                                 0, 1) == ANIMATION_IS_ART &&
          art == ClampUnsigned_0202dcec(ReadRuleBits(record, ANIMATION_ART_BIT, ANIMATION_FIELD_WIDTH),
                                        0, 3))
        return 1;
    }
    for (int i = 0; i < MICROGAME_RULE_ITEMS; i++) {
      u8 *record = block + OFFSET_OF(SavedRule, actions) + i * GAME_ACTION_SIZE;
      if (!ClampUnsigned_0202dcec(ReadRuleBits(record, RULE_KIND_BIT, RULE_KIND_WIDTH), 0,
                                  ACTION_START_POSITION))
        break;
      if (ClampUnsigned_0202dcec(ReadRuleBits(record, RULE_KIND_BIT, RULE_KIND_WIDTH), 0,
                                 ACTION_START_POSITION) == ACTION_ANIMATION &&
          ClampUnsigned_0202dcec(ReadRuleBits(record, ANIMATION_MODE_BIT, ANIMATION_FIELD_WIDTH),
                                 0, 1) == 0 &&  // 0 = play
          art == ClampUnsigned_0202dcec(ReadRuleBits(record, ANIMATION_ART_BIT, ANIMATION_FIELD_WIDTH),
                                        0, 3))
        return 1;
    }
  }
  return 0;
}
