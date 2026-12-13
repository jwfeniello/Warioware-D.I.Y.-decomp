/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RuleHasLessonEntries main_0202e3b4_usa_ast
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern unsigned int ReadRuleBits();
extern unsigned int ClampUnsigned_0202dcec();

/* Returns 1 when a condition or action of rule `ruleIndex` of `object` has a
 * lesson state (RULE_LOCK_DISABLED or RULE_LOCK_OPEN), looking at the
 * entries up to the first empty one. `rules` is the packed rule table
 * (game + GAME_RULES). */
int RuleHasLessonEntries(u8 *rules, int object, int ruleIndex)
{
  u8 *rule;
  int i;
  unsigned int kind;
  unsigned int lock;
  int j;
  u8 *actions;
  unsigned int actionKind;
  unsigned int actionLock;
  rule = (rules + (GAME_RULES_PER_OBJECT * object)) + (GAME_RULE_SIZE * ruleIndex);
  for (i = 0; i < 6; ++i)
  {
    kind = ReadRuleBits(rule + (GAME_CONDITION_SIZE * i), RULE_KIND_BIT, RULE_KIND_WIDTH);
    if (ClampUnsigned_0202dcec(kind, 0, 6u) == 0)
    {
      break;
    }
    lock = ReadRuleBits(rule + (GAME_CONDITION_SIZE * i), RULE_CONDITION_LOCK_BIT, RULE_LOCK_WIDTH);
    if (ClampUnsigned_0202dcec(lock, 0, 2u) != RULE_LOCK_NONE)
    {
      return 1;
    }
  }

  j = 0;
  actions = rule;
  actions = actions + OFFSET_OF(SavedRule, actions);
  while (j < 6)
  {
    actionKind = ReadRuleBits(actions + (GAME_ACTION_SIZE * j), RULE_KIND_BIT, RULE_KIND_WIDTH);
    if (ClampUnsigned_0202dcec(actionKind, 0, 7u) == 0)
    {
      break;
    }
    actionLock = ReadRuleBits(actions + (GAME_ACTION_SIZE * j), RULE_ACTION_LOCK_BIT, RULE_LOCK_WIDTH);
    if (ClampUnsigned_0202dcec(actionLock, 0, 2u) != RULE_LOCK_NONE)
    {
      return 1;
    }
    ++j;
  }

  return 0;
}
