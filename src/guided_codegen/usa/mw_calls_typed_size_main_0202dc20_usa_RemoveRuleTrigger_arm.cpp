/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveRuleTrigger main_0202dc20_usa_RemoveRuleTrigger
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

extern "C" void RemoveRuleTrigger(u8 *rule, int index) {
  if (index < 0 || index >= 6)
    return;
  u8 *record = (rule + 0 + index * 8);
  if (ClampUnsigned_0202dcec(ReadRuleBits(record, 52, 2), 0, 2)) {
    WriteRuleBits(record, 52, 2, 1);
    return;
  }
  for (; index < 5; index++) {
    ((RuleField8 *)(rule + 0))[index] = ((RuleField8 *)(rule + 0))[index + 1];
  }
  for (; index < 6; index++) {
    MemFill32_0209561c((rule + 0 + index * 8), 0, 8);
    WriteRuleBits((rule + 0 + index * 8), 0, 4, 0);
  }
}
