typedef unsigned char u8;
struct Script {
  u8 header[0x2a30], rows[6][6];
};
extern "C" {
extern u8 target_021cad24[];
unsigned target_0202d690(u8 *, int, int);
}

extern "C" void target_020b68d0(u8 *, unsigned);

extern "C" int ov019_02208788_usa_CheckLessonAlternatingObjectRules() {
  int row;
  int i;
  Script *script;
  u8 found[2];
  u8 used[15], alternate[15];
  script = (Script *)(*(u8 **)(target_021cad24 + 0xb2c) + 0xbb89);
  target_020b68d0(found, 2);
  row = 0;
  for (; row < 6; ++row) {
    for (int k = 0; k < 15; ++k) {
      used[k] = 0;
      alternate[k] = 0;
    }
    u8 *line = script->rows[row];
    for (i = 0; i < 6; ++i) {
      u8 *rule = line + i;
      unsigned type = target_0202d690(rule, 0, 4);
      if (type == 0)
        break;
      if (type == 1) {
        used[target_0202d690(rule, 4, 4)] = 1;
      } else if (type == 2)
        alternate[target_0202d690(line + i, 4, 4)] = 1;
    }
    if (used[0] && !alternate[0] && used[1] && !alternate[1] && !used[2] &&
        alternate[2])
      found[0] = 1;
    if (used[0] && !alternate[0] && !used[1] && alternate[1] && used[2] &&
        !alternate[2])
      found[1] = 1;
  }
  return found[0] && found[1];
}
