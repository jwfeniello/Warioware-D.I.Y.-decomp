typedef unsigned char u8;
extern "C" {
int target_02030a34(u8 *, int, int), target_020313b4(u8 *);
void target_0202f5a8(u8 *, const u8 *),
    target_0202d610(u8 *, unsigned, unsigned, unsigned);
unsigned target_0202d690(const u8 *, int, int),
    target_0202dcec(unsigned, unsigned, unsigned);
}
static inline unsigned ReadPackedField(const u8 *entry, int offset, int width,
                                       unsigned maximum) {
  return target_0202dcec(target_0202d690(entry, offset, width), 0, maximum);
}

extern "C" int main_0202ff04_usa_CopyMicrogameObjectRules(u8 *game, int src,
                                                          int dst) {
  if (src == dst)
    return 0;
  if (src < 0 || src >= 15)
    return 0;
  if (dst < 0 || dst >= 15)
    return 0;
  if (!target_02030a34(game, src, 0))
    return 0;
  int ruleIndex;
  int triggerIndex;
  u8 *source;
  u8 *dest;
  u8 *rule;
  source = game + 0xbb89 + src * 720;
  dest = game + 0xbb89 + dst * 720;
  for (ruleIndex = 0; ruleIndex < 6; ++ruleIndex) {
    rule = dest + ruleIndex * 120;
    target_0202f5a8(rule, source + ruleIndex * 120);
    for (triggerIndex = 0; triggerIndex < 6; ++triggerIndex) {
      u8 *trigger = rule + triggerIndex * 8;
      if (ReadPackedField(trigger, 0, 4, 6) == 4 &&
          src == ReadPackedField(trigger, 12, 4, 14))
        target_0202d610(trigger, 12, 4, dst);
    }
  }
  for (int layer = target_020313b4(game) - 2; layer >= 0; --layer) {
    signed char value = *(signed char *)(game + layer + 0xe5f6);
    ((signed char *)(game + layer + 0xe5f6))[1] = value;
  }
  game[0xe5f6] = dst;
  return 1;
}
