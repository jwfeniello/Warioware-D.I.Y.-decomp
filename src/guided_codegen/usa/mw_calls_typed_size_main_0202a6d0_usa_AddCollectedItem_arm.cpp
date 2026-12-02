typedef unsigned char u8;

extern "C" int main_0202a6d0_usa_AddCollectedItem(u8 *save, int item,
                                                  int ignoreLimit) {
  if (item - 1 < 0)
    return 0;
  if (!ignoreLimit && save[0x2d7e] >= 10)
    return 0;
  u8 count = save[0x2b30];
  if (count >= 128)
    return 0;
  for (int i = 0; i < count; ++i)
    if ((save + i)[0x2b31] == item - 1)
      return 0;
  (save + (item - 1))[0x2bb1] = 1;
  (save + save[0x2b30])[0x2b31] = item - 1;
  ++save[0x2b30];
  ++save[0x2d7e];
  return 1;
}
