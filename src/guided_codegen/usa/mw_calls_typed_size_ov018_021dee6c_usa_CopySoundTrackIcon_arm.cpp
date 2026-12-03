typedef unsigned char u8;
extern "C" {
int target_0200aa84(u8 *), target_01ff8a38(u8 *, int, int);
void target_01ff89bc(u8 *, int, int, int), target_01ff87cc(u8 *, int, int);
}

extern "C" void ov018_021dee6c_usa_CopySoundTrackIcon(u8 *s, u8 *w) {
  unsigned short tile = target_0200aa84(w + 0xc8);
  int track = *(int *)(s + 0x8270);
  int index =
      (*(u8 **)(s + 0x8268) + 276 * (*(int *)(s + 0x826c)) + track)[0x111];
  if (track == 4)
    index += 48;
  int row = index / 16, col = index % 16;
  long x, y;
  for (y = 0; (int)y < 16; y++) {
    for (x = 0; (int)x < 16; x++) {
      int pixel = target_01ff8a38(s + 0x100, x + 16 * col, y + 16 * row);
      target_01ff89bc(s + 0xd8, x, y, pixel);
    }
  }
  target_01ff87cc(s + 0xd8, 24, tile * 128);
}
