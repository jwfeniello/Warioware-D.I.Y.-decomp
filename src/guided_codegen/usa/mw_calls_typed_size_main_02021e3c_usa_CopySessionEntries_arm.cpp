typedef unsigned char u8;
extern "C" void target_020956d8(const void *, void *, unsigned);
static inline const unsigned &Lesser(const unsigned &a, const unsigned &b) {
  return a < b ? a : b;
}

extern "C" void main_02021e3c_usa_CopySessionEntries(u8 *s, void *dst,
                                                     unsigned n) {
  if (*(void **)(s + 0x31cc) && dst) {
    unsigned available = *(unsigned *)(s + 0x8c);
    n = Lesser(available, n);
    if (n)
      target_020956d8(*(void **)(s + 0x31cc), dst, n * 12);
  }
}
