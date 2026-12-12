/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRuleEntries main_0202f5a8_usa_CopyRuleEntries
/* NAMES END */
typedef unsigned char u8;
struct TriggerSet {
  u8 bytes[48];
};
struct ActionSet {
  u8 bytes[72];
};
struct Rule {
  TriggerSet triggers;
  ActionSet actions;
};

extern "C" Rule *CopyRuleEntries(Rule *to, const Rule *from) {
  to->triggers = from->triggers;
  to->actions = from->actions;
  return to;
}
