typedef unsigned char u8;
struct Entry {
  int bank, slot;
};
extern "C" {
extern u8 target_01ffe200[];
void target_02037bd4(void *, void *, int, int, int),
    target_021e3be4(void *, u8), target_021e3f40(void *),
    target_02005ba4(void *, int), target_021e39ac(void *, int),
    target_021e16f4(void *, void *);
int target_01ff80b4(void *, int, int);
}

extern "C" void ov007_021e04d8_usa_ToggleRecordShuffle(u8 *s, u8 *w) {
  Entry keep =
      *(Entry *)(s + 8 * (*(int *)(s + 4 * (*(int *)(s + 0x11c40)) + 0x11c44)) +
                 0x11388);
  if (s[0x11f3c]) {
    target_02037bd4(s, w, 0, 2, 0);
    s[0x11f3c] = 0;
  } else {
    target_02037bd4(s, w, 0, 1, 0);
    s[0x11f3c] = 1;
  }
  target_021e3be4(s, s[0x11f3c]);
  for (int i = 0; i < *(int *)(s + 0x11384); i++) {
    if (keep.bank ==
            *(int *)(s + 8 * (*(int *)(s + 4 * i + 0x11c44)) + 0x11388) &&
        keep.slot ==
            *(int *)(s + 8 * (*(int *)(s + 4 * i + 0x11c44)) + 0x1138c))
      *(int *)(s + 0x11c40) = i;
  }
  target_021e3f40(s);
  if (s[0x11f3c])
    target_02005ba4(s + 0xf350, 52);
  else
    target_02005ba4(s + 0xf350, 53);
}
