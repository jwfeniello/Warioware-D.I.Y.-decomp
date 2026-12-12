/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMicrogameObjectReferenced main_0202df5c_usa_IsMicrogameObjectReferenced
#define CountRuleActions target_0202de40
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern "C" {
int CountRuleActions(const u8 *);  // actions of a packed rule
unsigned ReadRuleBits(const u8 *, int, int),
    ClampUnsigned_0202dcec(unsigned, unsigned, unsigned);
}
// A packed bit field clamped to 0..maximum, as the decoder reads it.
static inline unsigned ReadPackedField(const u8 *entry, int offset, int width,
                                       unsigned maximum) {
  return ClampUnsigned_0202dcec(ReadRuleBits(entry, offset, width), 0, maximum);
}

// Returns 1 when a rule of any other object names `objectId`: a contact
// condition with it, a switch condition on it, a start position attached to
// it, or a move action that heads for it, swaps or follows it. `rules` is
// the packed rule table (game + GAME_RULES). Bit positions are those of
// DecodeMicrogameRulesAndInitializeObjects.
extern "C" int IsMicrogameObjectReferenced(const u8 *rules, int objectId) {
  if (objectId < 0 || objectId >= MICROGAME_OBJECTS)
    return 0;
  for (int id = 0; id < MICROGAME_OBJECTS; ++id) {
    if (objectId == id)
      continue;
    const u8 *object = rules + id * GAME_RULES_PER_OBJECT;
    if (!CountRuleActions(object))  // no start rule: no object
      continue;
    for (int ruleIndex = 0; ruleIndex < MICROGAME_RULES; ++ruleIndex) {
      const u8 *rule = object + ruleIndex * GAME_RULE_SIZE;
      if (!CountRuleActions(rule))
        continue;
      for (int i = 0; i < MICROGAME_RULE_ITEMS; ++i) {
        const u8 *entry = rule + i * GAME_CONDITION_SIZE;
        if (!ReadPackedField(entry, RULE_KIND_BIT, RULE_KIND_WIDTH, CONDITION_OUTCOME))
          break;
        switch (ReadPackedField(entry, RULE_KIND_BIT, RULE_KIND_WIDTH, CONDITION_OUTCOME)) {
        case CONDITION_CONTACT:
          // bits 50-51: shape; bits 6-9: the other object
          if (ReadPackedField(entry, 50, 2, 1) == CONTACT_OBJECT &&
              objectId == ReadPackedField(entry, 6, 4, 14))
            return 1;
          break;
        case CONDITION_SWITCH:
          // bits 12-15: the object whose switch is tested
          if (objectId == ReadPackedField(entry, 12, 4, 14))
            return 1;
          break;
        }
      }
      for (int i = 0; i < MICROGAME_RULE_ITEMS; ++i) {
        const u8 *entry = rule + OFFSET_OF(SavedRule, actions) + i * GAME_ACTION_SIZE;
        if (!ReadPackedField(entry, RULE_KIND_BIT, RULE_KIND_WIDTH, ACTION_START_POSITION))
          break;
        switch (ReadPackedField(entry, RULE_KIND_BIT, RULE_KIND_WIDTH, ACTION_START_POSITION)) {
        case ACTION_START_POSITION:
          if (ReadPackedField(entry, START_PLACEMENT_BIT, START_PLACEMENT_WIDTH, 1) ==
                  START_PLACEMENT_ATTACHED &&
              objectId == ReadPackedField(entry, START_PARENT_BIT, START_PARENT_WIDTH, 14))
            return 1;
          break;
        case ACTION_MOVE:
          // bits 4-7: enum MoveMode
          // Travel: bits 8-9 and 10-11 both 1 (probably "towards an
          // object"), bits 12-15 the object.
          if (ReadPackedField(entry, 4, 4, 5) == MOVE_TRAVEL &&
              ReadPackedField(entry, 8, 2, 1) == 1 &&
              ReadPackedField(entry, 10, 2, 1) == 1 &&
              objectId == ReadPackedField(entry, 12, 4, 14))
            return 1;
          // Place: bits 8-11 equal to 1 (probably "at an object"), bits
          // 18-21 the object.
          if (ReadPackedField(entry, 4, 4, 5) == MOVE_PLACE &&
              ReadPackedField(entry, 8, 4, 1) == 1 &&
              objectId == ReadPackedField(entry, 18, 4, 14))
            return 1;
          // Swap and follow: bits 8-11 the other object.
          if (ReadPackedField(entry, 4, 4, 5) == MOVE_SWAP &&
              objectId == ReadPackedField(entry, 8, 4, 14))
            return 1;
          if (ReadPackedField(entry, 4, 4, 5) == MOVE_FOLLOW &&
              objectId == ReadPackedField(entry, 8, 4, 14))
            return 1;
          // The retail routine repeats this subtype check.
          if (ReadPackedField(entry, 4, 4, 5) == MOVE_FOLLOW &&
              objectId == ReadPackedField(entry, 8, 4, 14))
            return 1;
          break;
        }
      }
    }
  }
  return 0;
}
