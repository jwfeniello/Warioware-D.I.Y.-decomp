typedef unsigned char u8;
extern "C" {
int target_02030964(u8 *, int), target_0202de40(u8 *),
    target_0202d690(u8 *, int, int), target_0202dcec(int, int, int),
    target_0202d6f8(u8 *, int, int);
}

extern "C" int main_02030b3c_usa_ObjectRulesReferenceValue(u8 *game, int obj,
                                                           int value) {
  if (!target_02030964(game, obj))
    return 0;
  for (int rule = 0; rule < 6; rule++) {
    u8 *block = (game + 0xbb89 + obj * 720) + rule * 120;
    if (!target_0202de40(block))
      continue;
    for (int i = 0; i < 6; i++) {
      u8 *record = block + 0 + i * 8;
      if (!target_0202dcec(target_0202d690(record, 0, 4), 0, 6))
        break;
      if (target_0202dcec(target_0202d690(record, 0, 4), 0, 6) == 5 &&
          target_0202dcec(target_0202d690(record, 4, 8), 0, 1) == 0 &&
          value == target_0202dcec(target_0202d690(record, 12, 8), 0, 3))
        return 1;
    }
    for (int i = 0; i < 6; i++) {
      u8 *record = block + 48 + i * 12;
      if (!target_0202dcec(target_0202d690(record, 0, 4), 0, 7))
        break;
      if (target_0202dcec(target_0202d690(record, 0, 4), 0, 7) == 4 &&
          target_0202dcec(target_0202d690(record, 4, 8), 0, 1) == 0 &&
          value == target_0202dcec(target_0202d690(record, 12, 8), 0, 3))
        return 1;
    }
  }
  return 0;
}
