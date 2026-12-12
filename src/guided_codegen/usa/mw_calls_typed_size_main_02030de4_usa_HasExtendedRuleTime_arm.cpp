/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasExtendedRuleTime main_02030de4_usa_HasExtendedRuleTime
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define ReadSignedRuleBits target_0202d6f8
#define CountActiveRuleEntries target_0202de40
#define IsObjectSlotUsed target_02030964
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int IsObjectSlotUsed(u8 *, int), CountActiveRuleEntries(u8 *),
    ReadRuleBits(u8 *, int, int), ClampUnsigned_0202dcec(int, int, int),
    ReadSignedRuleBits(u8 *, int, int);
}

extern "C" int HasExtendedRuleTime(u8 *game) {
  for (int obj = 0; obj < 15; obj++) {
    if (!IsObjectSlotUsed(game, obj))
      continue;
    if (!CountActiveRuleEntries((game + 0xbb89 + obj * 720)))
      continue;
    for (int rule = 0; rule < 6; rule++) {
      u8 *block = (game + 0xbb89 + obj * 720) + rule * 120;
      if (!CountActiveRuleEntries(block))
        continue;
      for (int i = 0; i < 6; i++) {
        u8 *record = block + i * 8;
        if (!ClampUnsigned_0202dcec(ReadRuleBits(record, 0, 4), 0, 6))
          break;
        if (ClampUnsigned_0202dcec(ReadRuleBits(record, 0, 4), 0, 6) == 2) {
          switch (ClampUnsigned_0202dcec(ReadRuleBits(record, 4, 8), 0, 1)) {
          case 0:
            if (ReadSignedRuleBits(record, 12, 8) >= 32)
              return 1;
            break;
          case 1:
            if (ReadSignedRuleBits(record, 12, 8) >= 32)
              return 1;
            if (ReadSignedRuleBits(record, 20, 8) >= 32)
              return 1;
            break;
          }
        }
      }
    }
  }
  return 0;
}
