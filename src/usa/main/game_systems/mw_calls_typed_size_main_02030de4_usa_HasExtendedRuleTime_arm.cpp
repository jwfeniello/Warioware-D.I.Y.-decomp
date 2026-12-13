/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasExtendedRuleTime main_02030de4_usa_HasExtendedRuleTime
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define ReadSignedRuleBits target_0202d6f8
#define CountRuleActions target_0202de40
#define IsObjectSlotUsed target_02030964
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern "C" {
int IsObjectSlotUsed(u8 *, int), CountRuleActions(u8 *),
    ReadRuleBits(u8 *, int, int), ClampUnsigned_0202dcec(int, int, int),
    ReadSignedRuleBits(u8 *, int, int);
}
// Time condition fields: bits 4-11 the mode (enum TimeTest), and signed
// 8-bit steps at bits 12 (the step, or the low end of a random range) and
// 20 (the high end).
#define TIME_MODE_BIT 4
#define TIME_MODE_WIDTH 8
#define TIME_STEP_BIT 12
#define TIME_STEP_HIGH_BIT 20
#define TIME_STEP_WIDTH 8

// Returns 1 when a time condition of any object waits for step 32 or later,
// which only a long microgame reaches (MICROGAME_SHORT_STEPS).
extern "C" int HasExtendedRuleTime(u8 *game) {
  for (int obj = 0; obj < MICROGAME_OBJECTS; obj++) {
    if (!IsObjectSlotUsed(game, obj))
      continue;
    if (!CountRuleActions((game + GAME_RULES + obj * GAME_RULES_PER_OBJECT)))
      continue;  // no start rule
    for (int rule = 0; rule < MICROGAME_RULES; rule++) {
      u8 *block = (game + GAME_RULES + obj * GAME_RULES_PER_OBJECT) + rule * GAME_RULE_SIZE;
      if (!CountRuleActions(block))
        continue;
      for (int i = 0; i < MICROGAME_RULE_ITEMS; i++) {
        u8 *record = block + i * GAME_CONDITION_SIZE;
        if (!ClampUnsigned_0202dcec(ReadRuleBits(record, RULE_KIND_BIT, RULE_KIND_WIDTH), 0,
                                    CONDITION_OUTCOME))
          break;
        if (ClampUnsigned_0202dcec(ReadRuleBits(record, RULE_KIND_BIT, RULE_KIND_WIDTH), 0,
                                   CONDITION_OUTCOME) == CONDITION_TIME) {
          switch (ClampUnsigned_0202dcec(ReadRuleBits(record, TIME_MODE_BIT, TIME_MODE_WIDTH), 0, 1)) {
          case TIME_AT_STEP:
            if (ReadSignedRuleBits(record, TIME_STEP_BIT, TIME_STEP_WIDTH) >= MICROGAME_SHORT_STEPS)
              return 1;
            break;
          case TIME_RANDOM_STEP:
            if (ReadSignedRuleBits(record, TIME_STEP_BIT, TIME_STEP_WIDTH) >= MICROGAME_SHORT_STEPS)
              return 1;
            if (ReadSignedRuleBits(record, TIME_STEP_HIGH_BIT, TIME_STEP_WIDTH) >= MICROGAME_SHORT_STEPS)
              return 1;
            break;
          }
        }
      }
    }
  }
  return 0;
}
