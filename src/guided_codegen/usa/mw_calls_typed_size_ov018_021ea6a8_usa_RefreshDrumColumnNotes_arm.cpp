typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2c50;
extern int target_021a2bac, target_021a2c48;
extern u8 target_021a2760[];
void target_021ea214(u8 *), target_021eae58(u8 *, int),
    target_021eaeac(u8 *, int), target_02039814(u8 *, int),
    target_021e6f48(u8 *, int), target_021e973c(u8 *), target_021e9834(u8 *);
int target_0200c3cc(u8 *, int);
}
struct Bar {
  u8 data[0x114];
};
struct W {
  u8 bytes[368];
};
extern "C" {
void target_0200aa2c(u8 *, short), target_0200ea20(u8 *, int);
}

extern "C" void ov018_021ea6a8_usa_RefreshDrumColumnNotes(u8 *s, int step) {
  int scroll = *(short *)(s + 0xafc8) - 120;
  for (int row = 0; row < 4; ++row) {
    int slot = step + (row << 5);
    int note =
        (step + (signed char *)(&((Bar *)target_021a2c50)[target_021a2bac]) +
         (row << 5))[135];
    u8 *w = ((W *)(s + 0xb08c))[slot].bytes;
    target_0200aa2c(w + 200, note + 83);
    *(short *)(w + 22) = (-note) * 11 + 72;
    target_0200ea20(w, note != -1);
    w[32] |= 16;
    if (scroll + *(short *)(w + 20) < -96)
      target_0200ea20(w, 0);
    if (scroll + *(short *)(w + 20) > 96)
      target_0200ea20(w, 0);
    int sel = *(int *)(s + 0x2b754);
    if (sel == step && row != 0) {
      long pos = (long)target_021a2c50 + target_021a2bac * 276;
      pos += sel;
      if (note == ((signed char *)pos)[135])
        target_0200ea20(w, 0);
    }
  }
}
