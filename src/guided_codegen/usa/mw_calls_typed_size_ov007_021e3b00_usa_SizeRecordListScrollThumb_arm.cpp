typedef unsigned char u8;
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(void *);
void target_02005ba4(void *, int);
}

extern "C" void ov007_021e3b00_usa_SizeRecordListScrollThumb(u8 *s) {
  int count = *(int *)(s + 0x11384);
  int ratio = (count <= 5 ? 4096 : 20480 / count);
  int height = (ratio * 64) / 4096 + 8;
  (*(int *)(s + 0x11f80)) = height;
  (*(int *)(s + 0x11f84)) = height / 8;
  int left = (*(int *)(s + 0x11f80));
  for (int i = 0; i < (*(int *)(s + 0x11f84)) + 1; i++) {
    if (left >= 8)
      ((int *)(s + 0x11f88))[i] = i * 8 + 85;
    else
      ((int *)(s + 0x11f88))[i] = left + 85 + (i - 1) * 8;
    left -= 8;
  }
  for (int i = (*(int *)(s + 0x11f84)) + 1; i < 9; i++)
    ((int *)(s + 0x11f88))[i] = ((int *)(s + 0x11f88))[(*(int *)(s + 0x11f84))];
  *(int *)(s + 0x11fac) = 151 - (*(int *)(s + 0x11fa8) + 2);
}
