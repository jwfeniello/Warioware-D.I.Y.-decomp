typedef unsigned char u8;
extern "C" {
extern int target_020c0df0[];
int target_0202a4d8(u8 *, int, int), target_0202a4fc(u8 *, int, int);
}

extern "C" int main_0202a0d0_usa_UnlockNextAlternateRow(u8 *save) {
  int total = target_020c0df0[0];
  int i;
  for (i = 0; i < total; ++i)
    if (!(save + i)[0xa94])
      break;
  int width = target_020c0df0[1];
  int row = i / width;
  if (row == 0) {
    for (int i = 0; i < target_020c0df0[1]; ++i)
      if (!target_0202a4fc(save, 0, row * target_020c0df0[1] + i))
        (save + i + row * target_020c0df0[1])[0xa94] = 1;
  } else if (row < total / width) {
    int complete = 1;
    for (int j = 0; j < target_020c0df0[1]; ++j)
      if (target_0202a4fc(save, 0, (row - 1) * target_020c0df0[1] + j) != 3) {
        complete = 0;
        break;
      }
    if (complete) {
      for (int i = 0; i < target_020c0df0[1]; ++i)
        if (!target_0202a4fc(save, 0, row * target_020c0df0[1] + i))
          (save + i + row * target_020c0df0[1])[0xa94] = 1;
      return 1;
    }
  }
  return 0;
}
