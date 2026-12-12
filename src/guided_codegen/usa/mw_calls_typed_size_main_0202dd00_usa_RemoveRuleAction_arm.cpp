/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveRuleAction main_0202dd00_usa_RemoveRuleAction
#define WriteRuleBits target_0202d610
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define MemFill32_0209561c target_0209561c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int ReadRuleBits(const u8 *, int, int), ClampUnsigned_0202dcec(int, int, int);
void WriteRuleBits(u8 *, int, int, unsigned), MemFill32_0209561c(u8 *, int, int);
}
struct RuleField8 {
  u8 bytes[8];
};
struct RuleField12 {
  u8 bytes[12];
};

extern "C" void RemoveRuleAction(u8 *rule, int index) {
  if (index < 0 || index >= 6)
    return;
  u8 *record = (rule + 48 + index * 12);
  if (ClampUnsigned_0202dcec(ReadRuleBits(record, 68, 2), 0, 2)) {
    WriteRuleBits(record, 68, 2, 1);
    return;
  }
  for (; index < 5; index++) {
    ((RuleField12 *)(rule + 48))[index] =
        *(RuleField12 *)(rule + index * 12 + 60);
  }
  for (; index < 6; index++) {
    MemFill32_0209561c((rule + 48 + index * 12), 0, 12);
    WriteRuleBits((rule + 48 + index * 12), 0, 4, 0);
  }
}
