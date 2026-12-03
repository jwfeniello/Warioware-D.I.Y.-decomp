typedef unsigned char u8;
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(void *);
void target_02005ba4(void *, int);
}

extern "C" void ov007_021e2140_usa_DragRecordVolumeSlider(u8 *s, u8 *widget) {
  int x = *(int *)(s + 0x11f5c) +
          (*target_020059b4(target_020c97d8) - *(int *)(s + 0x11f54));
  if (x > 243)
    x = 243;
  if (x < 197)
    x = 197;
  *(short *)(widget + 20) = x;
  int prev = (*(int *)(s + 0x11f34));
  (*(int *)(s + 0x11f34)) = ((x - 197) << 12) / 46;
  if (x >= 243)
    (*(int *)(s + 0x11f34)) = 4096;
  if (x <= 197)
    (*(int *)(s + 0x11f34)) = 0;
  for (int i = 0; i < 16; i++) {
    int threshold = (i << 12) / 16;
    if ((prev < threshold && (*(int *)(s + 0x11f34)) >= threshold) ||
        (prev >= threshold && (*(int *)(s + 0x11f34)) < threshold)) {
      target_02005ba4(s + 0xf350, 58);
      return;
    }
  }
}
