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

extern "C" void ov007_021e3be4_usa_BuildRecordPlayOrder(u8 *s, u8 shuffle) {
  for (int i = 0; i < 180; i++)
    *(int *)(s + i * 4 + 0x11c44) = i;
  target_021e39ac(s, *(int *)(s + 0x11380));
  if (shuffle) {
    for (int i = 0; i < *(int *)(s + 0x11384); i++) {
      int idx = target_01ff80b4(target_01ffe200, 0, *(int *)(s + 0x11384) - 1);
      Entry *a = (Entry *)(s + i * 8 + 0x11388);
      Entry *b = (Entry *)(s + 0x11388) + idx;
      Entry tmp = *a;
      target_021e16f4(a, b);
      target_021e16f4(b, &tmp);
    }
  }
}
