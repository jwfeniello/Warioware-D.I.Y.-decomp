typedef unsigned char u8;
struct Script {
  u8 header[0x2a30], rows[6][6];
};
extern "C" {
extern u8 target_021cad24[];
unsigned target_0202d690(u8 *, int, int);
}

extern "C" int ov019_02208520_usa_CheckLessonExclusiveObjectRules() {
  u8 used[15], seen[15];
  int row = 0;
  int i = 0;
  Script *script = (Script *)(*(u8 **)(target_021cad24 + 0xb2c) + 0xbb89);
  for (int k = 0; k < 15; ++k)
    seen[k] = 0;
  for (row = 0; row < 6; ++row) {
    for (int k = 0; k < 15; ++k) {
      used[k] = 0;
    }
    i = 0;
    u8 *line = script->rows[row];
    for (i = 0; i < 6; ++i) {
      u8 *rule = line + i;
      unsigned type = target_0202d690(rule, 0, 4);
      if (type == 0)
        break;
      if (type == 1) {
        used[target_0202d690(rule, 4, 4)] = 1;
      }
    }
    if (used[0] && !used[1] && !used[2])
      seen[0] = 1;
    if (!used[0] && used[1] && !used[2])
      seen[1] = 1;
    if (!used[0] && !used[1] && used[2])
      seen[2] = 1;
  }
  return seen[0] && seen[1] && seen[2];
}
