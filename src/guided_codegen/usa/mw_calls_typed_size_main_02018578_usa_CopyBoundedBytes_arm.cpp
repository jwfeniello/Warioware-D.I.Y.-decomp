/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyBoundedBytes main_02018578_usa_CopyBoundedBytes
#define MpAssertFailed target_0201856c
/* NAMES END */
typedef unsigned char u8;
/* MpAssertFailed (0x0201856c) is the multiplayer code's assertion failure:
 * it takes the source line and never returns. */
extern "C" void MpAssertFailed(int line);

/* Copies `size` bytes from `source` (`length` bytes long) starting at `pos`
 * to `out`, stopping at the end of the source, and returns the position
 * after the last byte read. DecodeRecordBlock reads record fields with it.
 * The assertion fires when the read would reach the end. */
extern "C" int CopyBoundedBytes(u8 *source, unsigned length,
                                unsigned pos, u8 *out,
                                unsigned size) {
  if (pos + size >= length)
    MpAssertFailed(320);
  for (unsigned i = 0; i < size; ++i) {
    if (pos >= length)
      return pos;
    out[i] = source[pos++];
  }
  return pos;
}
