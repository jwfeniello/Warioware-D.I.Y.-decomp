/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRuleEntries main_0202f5a8_usa_CopyRuleEntries
/* NAMES END */
#include "wwdiy/microgame.h"

// The six conditions and six actions of a packed rule, copied as two blocks.
struct RuleConditions {
  SavedCondition items[6];
};
struct RuleActions {
  SavedAction items[6];
};
struct RuleParts {
  RuleConditions conditions;
  RuleActions actions;
};

// Copies a packed rule (SavedRule): its conditions, then its actions.
// Returns `to`.
extern "C" RuleParts *CopyRuleEntries(RuleParts *to, const RuleParts *from) {
  to->conditions = from->conditions;
  to->actions = from->actions;
  return to;
}
