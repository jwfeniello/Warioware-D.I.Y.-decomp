typedef unsigned char u8;
extern "C" {
extern int target_020c0df0[];
int target_0202a4d8(u8 *, int, int), target_0202a4fc(u8 *, int, int);
}

extern "C" int main_02029f40_usa_CountActiveRowEntries(u8 *save, int group,
                                                       int row) {
  int count = 0;
  for (int i = 0; i < 18; ++i) {
    u8 value = (save + group * 95 + row * 18 + i)[0x950];
    if (value && value != 3)
      ++count;
  }
  return count;
}
