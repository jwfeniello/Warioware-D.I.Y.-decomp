typedef unsigned char u8;
extern "C" {
int target_02030964(u8 *, int), target_0202de40(u8 *),
    target_0202d690(u8 *, int, int), target_0202dcec(int, int, int),
    target_0202d6f8(u8 *, int, int);
}

extern "C" int main_02030de4_usa_HasExtendedRuleTime(u8 *game) {
  for (int obj = 0; obj < 15; obj++) {
    if (!target_02030964(game, obj))
      continue;
    if (!target_0202de40((game + 0xbb89 + obj * 720)))
      continue;
    for (int rule = 0; rule < 6; rule++) {
      u8 *block = (game + 0xbb89 + obj * 720) + rule * 120;
      if (!target_0202de40(block))
        continue;
      for (int i = 0; i < 6; i++) {
        u8 *record = block + i * 8;
        if (!target_0202dcec(target_0202d690(record, 0, 4), 0, 6))
          break;
        if (target_0202dcec(target_0202d690(record, 0, 4), 0, 6) == 2) {
          switch (target_0202dcec(target_0202d690(record, 4, 8), 0, 1)) {
          case 0:
            if (target_0202d6f8(record, 12, 8) >= 32)
              return 1;
            break;
          case 1:
            if (target_0202d6f8(record, 12, 8) >= 32)
              return 1;
            if (target_0202d6f8(record, 20, 8) >= 32)
              return 1;
            break;
          }
        }
      }
    }
  }
  return 0;
}
