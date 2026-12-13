/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountRuleActions main_0202de40_usa_variable_lifetimes
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
/* NAMES END */
#include "wwdiy/microgame.h"

extern unsigned int ReadRuleBits();
extern unsigned int ClampUnsigned_0202dcec();

/* Counts the actions of a packed rule, up to the first empty one. Called on
 * an object's rules (rule 0), it tells whether the object has a start rule
 * and so exists in the rules (IsObjectRuleSlotUsed, AnyMicrogameObjectHasRule). */
int CountRuleActions(SavedRule *rule)
{
  SavedAction *actions;  /* declared first: the other order compiles differently */
  int count;
  unsigned int kind;

  count = 0;
  actions = rule->actions;
  while (count < 6)
  {
    kind = ReadRuleBits(actions[count].bits, RULE_KIND_BIT, RULE_KIND_WIDTH);
    if (ClampUnsigned_0202dcec(kind, 0, 7u) == 0)
      break;
    ++count;
  }
  return count;
}
