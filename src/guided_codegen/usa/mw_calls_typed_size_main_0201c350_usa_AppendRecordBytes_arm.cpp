/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AppendRecordBytes main_0201c350_usa_AppendRecordBytes
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned char u8;
extern "C" void MemCopyWrapper(int);

extern "C" int AppendRecordBytes(void *, u8 *dst,
                                                   unsigned pos, const u8 *data,
                                                   unsigned size) {
  for (unsigned i = 0; i < size; ++i) {
    if (pos >= 24)
      MemCopyWrapper(297);
    if (pos >= 24)
      break;
    dst[pos++] = data[i];
  }
  return pos;
}
