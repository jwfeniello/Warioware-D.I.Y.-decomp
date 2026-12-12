/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ObjectRulesReferenceValue main_02030b3c_usa_ObjectRulesReferenceValue
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define IsObjectSlotUsed target_02030964
#define CountActiveRuleEntries target_0202de40
#define ReadSignedRuleBits target_0202d6f8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int IsObjectSlotUsed(u8 *, int), CountActiveRuleEntries(u8 *),
    ReadRuleBits(u8 *, int, int), ClampUnsigned_0202dcec(int, int, int),
    ReadSignedRuleBits(u8 *, int, int);
}

extern "C" int ObjectRulesReferenceValue(u8 *game, int obj,
                                                           int value) {
  if (!IsObjectSlotUsed(game, obj))
    return 0;
  for (int rule = 0; rule < 6; rule++) {
    u8 *block = (game + 0xbb89 + obj * 720) + rule * 120;
    if (!CountActiveRuleEntries(block))
      continue;
    for (int i = 0; i < 6; i++) {
      u8 *record = block + 0 + i * 8;
      if (!ClampUnsigned_0202dcec(ReadRuleBits(record, 0, 4), 0, 6))
        break;
      if (ClampUnsigned_0202dcec(ReadRuleBits(record, 0, 4), 0, 6) == 5 &&
          ClampUnsigned_0202dcec(ReadRuleBits(record, 4, 8), 0, 1) == 0 &&
          value == ClampUnsigned_0202dcec(ReadRuleBits(record, 12, 8), 0, 3))
        return 1;
    }
    for (int i = 0; i < 6; i++) {
      u8 *record = block + 48 + i * 12;
      if (!ClampUnsigned_0202dcec(ReadRuleBits(record, 0, 4), 0, 7))
        break;
      if (ClampUnsigned_0202dcec(ReadRuleBits(record, 0, 4), 0, 7) == 4 &&
          ClampUnsigned_0202dcec(ReadRuleBits(record, 4, 8), 0, 1) == 0 &&
          value == ClampUnsigned_0202dcec(ReadRuleBits(record, 12, 8), 0, 3))
        return 1;
    }
  }
  return 0;
}
