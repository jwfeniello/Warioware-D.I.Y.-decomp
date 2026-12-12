/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyBoundedBytes main_02018578_usa_CopyBoundedBytes
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned char u8;
extern "C" void MemCopyWrapper(int);

extern "C" int CopyBoundedBytes(u8 *source, unsigned length,
                                                  unsigned pos, u8 *out,
                                                  unsigned size) {
  if (pos + size >= length)
    MemCopyWrapper(320);
  for (unsigned i = 0; i < size; ++i) {
    if (pos >= length)
      return pos;
    out[i] = source[pos++];
  }
  return pos;
}
