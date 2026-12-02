typedef unsigned char u8;
extern "C" {
int target_0202d690(const u8 *, int, int), target_0202dcec(int, int, int);
void target_0202d610(u8 *, int, int, unsigned), target_0209561c(u8 *, int, int);
}
struct RuleField8 {
  u8 bytes[8];
};

extern "C" void main_0202dc20_usa_RemoveRuleTrigger(u8 *rule, int index) {
  if (index < 0 || index >= 6)
    return;
  u8 *record = (rule + 0 + index * 8);
  if (target_0202dcec(target_0202d690(record, 52, 2), 0, 2)) {
    target_0202d610(record, 52, 2, 1);
    return;
  }
  for (; index < 5; index++) {
    ((RuleField8 *)(rule + 0))[index] = ((RuleField8 *)(rule + 0))[index + 1];
  }
  for (; index < 6; index++) {
    target_0209561c((rule + 0 + index * 8), 0, 8);
    target_0202d610((rule + 0 + index * 8), 0, 4, 0);
  }
}
