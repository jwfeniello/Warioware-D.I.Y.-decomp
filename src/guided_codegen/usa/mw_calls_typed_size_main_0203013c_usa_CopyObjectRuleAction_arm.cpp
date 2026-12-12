/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyObjectRuleAction main_0203013c_usa_CopyObjectRuleAction
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
/* NAMES END */
typedef unsigned char u8;
struct RuleAction {
  u8 bits[12];
};
extern "C" {
int IsObjectSlotUsed(u8 *, int), IsObjectRuleSlotUsed(u8 *, int, int);
}
struct Rule {
  u8 triggers[48];
  RuleAction acts[6];
};
struct ObjectRules {
  Rule rules[6];
};
struct Game {
  u8 pad[0xbb89];
  ObjectRules objects[15];
};

extern "C" int CopyObjectRuleAction(u8 *game, u8 *from,
                                                      int src, int dst,
                                                      int rule, int action) {
  if (!from)
    return 0;
  if (src < 0 || src >= 15)
    return 0;
  if (dst < 0 || dst >= 15)
    return 0;
  if (rule < 0 || rule >= 6)
    return 0;
  if (action < 0 || action >= 6)
    return 0;
  if (!IsObjectSlotUsed(game, src))
    return 0;
  if (!IsObjectSlotUsed(game, dst))
    return 0;
  if (!IsObjectRuleSlotUsed(from, src, rule))
    return 0;
  RuleAction *dest = &((Game *)game)->objects[dst].rules[rule].acts[action];
  (*dest) = ((ObjectRules *)(from + 0xbb89))[src].rules[rule].acts[action];
  return 1;
}
