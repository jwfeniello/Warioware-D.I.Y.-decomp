/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySessionEntries main_02021e3c_usa_CopySessionEntries
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned char u8;
extern "C" void MemCopyAsm(const void *, void *, unsigned);
static inline const unsigned &Lesser(const unsigned &a, const unsigned &b) {
  return a < b ? a : b;
}

extern "C" void CopySessionEntries(u8 *s, void *dst,
                                                     unsigned n) {
  if (*(void **)(s + 0x31cc) && dst) {
    unsigned available = *(unsigned *)(s + 0x8c);
    n = Lesser(available, n);
    if (n)
      MemCopyAsm(*(void **)(s + 0x31cc), dst, n * 12);
  }
}
