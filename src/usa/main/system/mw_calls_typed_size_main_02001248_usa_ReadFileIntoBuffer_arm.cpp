/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadFileIntoBuffer main_02001248_usa_ReadFileIntoBuffer
#define RetryCardOperation target_020076b4
#define gBackupDevice target_0219f920
#define InitFileHandle target_02098a98
#define DC_FlushRange target_02093e28
#define FreeHeapLocked target_0200274c
#define FileResetSeekState target_02098dc0
#define FS_OpenFile target_02098d78
#define FileRead target_02098f14
#define AllocWithFlags target_02002730
/* NAMES END */
#include "wwdiy/system.h"

/* An FSFile (NitroSDK), 0x48 bytes: only the file's extent in the ROM is
 * read here. */
struct File {
  unsigned header[9];
  unsigned start;   /* 0x24 */
  unsigned end;     /* 0x28 */
  unsigned tail[7];
};
extern "C" {
extern BackupDevice gBackupDevice;
void InitFileHandle(File *), RetryCardOperation(BackupDevice *),
    DC_FlushRange(void *, unsigned), FreeHeapLocked(void *),
    FileResetSeekState(File *);
int FS_OpenFile(File *, const char *),
    FileRead(File *, void *, unsigned);
void *AllocWithFlags(unsigned, int);
}

/* Reads the file at `path` into `data`, or into a new heap block when
 * `data` is null. A `*length` of 0 means the whole file and receives its
 * size. The save chip is checked (RetryCardOperation) after the open,
 * probably because both use the card bus. Returns the buffer, or null when
 * the file does not open or the read comes up short (the buffer is freed
 * then, also one the caller passed). */
extern "C" void *ReadFileIntoBuffer(const char *path, void *data,
                                    unsigned *length) {
  File file;
  InitFileHandle(&file);
  int opened = FS_OpenFile(&file, path);
  RetryCardOperation(&gBackupDevice);
  if (opened) {
    if (!*length)
      *length = file.end - file.start;
    if (!data)
      data = AllocWithFlags(*length, 0);
    DC_FlushRange(data, *length);
    if (FileRead(&file, data, *length) != *length && data) {
      FreeHeapLocked(data);
      data = 0;
    }
    FileResetSeekState(&file);
  }
  return data;
}
