/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearObjectRule main_02030520_usa_ClearObjectRule
#define WriteRuleBits target_0202d610
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int IsObjectRuleSlotUsed(u8 *, int, int), CountActiveMicrogameObjects(u8 *);
void WriteRuleBits(u8 *, int, int, int);
}
struct OrderTable {
  signed char entries[15];
};
struct OrderData {
  u8 pad[0xe5f6];
  signed char entries[15];
};

extern "C" void ClearObjectRule(u8 *game, int obj, int rule) {
  if (obj < 0 || obj >= 15 || rule < 0 || rule >= 6)
    return;
  if (!IsObjectRuleSlotUsed(game, obj, rule))
    return;
  if (rule == 0) {
    int i;
    int count = CountActiveMicrogameObjects(game);
    for (i = 0; i < count; i++) {
      if (obj == *(signed char *)(game + i + 0xe5f6))
        break;
    }
    for (; i < count - 1; i++)
      *(signed char *)(game + i + 0xe5f6) =
          *((signed char *)(game + i + 0xe5f6) + (int)1);
  }
  for (int i = 0; i < 6; i++)
    WriteRuleBits(game + 0xbb89 + obj * 720 + rule * 120 + i * 8, 0, 4, 0);
  for (int i = 0; i < 6; i++)
    WriteRuleBits(game + 0xbbb9 + obj * 720 + rule * 120 + i * 12, 0, 4, 0);
}
