/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AppendRecordBytes main_0201c350_usa_AppendRecordBytes
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8;
extern "C" void MpAssertFailed(int);

/* Copies `size` bytes to an encoded record at `pos` and returns the new
 * position; stops (with an assertion) at the end of the 24-byte record.
 * The first argument (the manager, probably) is unused. */
extern "C" int AppendRecordBytes(void *, u8 *record, unsigned pos,
                                 const u8 *data, unsigned size) {
  for (unsigned i = 0; i < size; ++i) {
    if (pos >= MP_RECORD_SIZE)
      MpAssertFailed(297);
    if (pos >= MP_RECORD_SIZE)
      break;
    record[pos++] = data[i];
  }
  return pos;
}
