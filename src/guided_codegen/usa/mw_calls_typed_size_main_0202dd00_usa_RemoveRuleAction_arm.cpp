typedef unsigned char u8;
extern "C" {
int target_0202d690(const u8 *, int, int), target_0202dcec(int, int, int);
void target_0202d610(u8 *, int, int, unsigned), target_0209561c(u8 *, int, int);
}
struct RuleField8 {
  u8 bytes[8];
};
struct RuleField12 {
  u8 bytes[12];
};

extern "C" void main_0202dd00_usa_RemoveRuleAction(u8 *rule, int index) {
  if (index < 0 || index >= 6)
    return;
  u8 *record = (rule + 48 + index * 12);
  if (target_0202dcec(target_0202d690(record, 68, 2), 0, 2)) {
    target_0202d610(record, 68, 2, 1);
    return;
  }
  for (; index < 5; index++) {
    ((RuleField12 *)(rule + 48))[index] =
        *(RuleField12 *)(rule + index * 12 + 60);
  }
  for (; index < 6; index++) {
    target_0209561c((rule + 48 + index * 12), 0, 12);
    target_0202d610((rule + 48 + index * 12), 0, 4, 0);
  }
}
