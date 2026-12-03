typedef unsigned char u8;
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(void *);
void target_02005ba4(void *, int);
}

extern "C" void ov007_021e3360_usa_AssignVisibleRecordRows(u8 *s) {
  u8 used[6], bound[6];
  (*(int *)(s + 0x11940)) = *(int *)(s + 0x1192c) / 16;
  for (int i = 0; i < 6; i++) {
    used[i] = 0;
    bound[i] = 0;
  }
  for (int i = 0; i < 6; i++) {
    int row = ((int *)(s + 0x11944))[i] - (*(int *)(s + 0x11940));
    if (row >= 0 && row < 6 && !used[row]) {
      used[row] = 1;
      bound[i] = 1;
    }
  }
  for (int j = 0; j < 6; j++) {
    if (used[j])
      continue;
    for (int i = 0; i < 6; i++) {
      if (bound[i])
        continue;
      ((int *)(s + 0x11944))[i] = (*(int *)(s + 0x11940)) + j;
      used[j] = 1;
      bound[i] = 1;
      break;
    }
  }
}
