/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadFileIntoBuffer main_02001248_usa_ReadFileIntoBuffer
#define gBackupDevice target_0219f920
#define InitFileHandle target_02098a98
#define RetryCardOperation target_020076b4
#define DC_FlushRange target_02093e28
#define FreeHeapLocked target_0200274c
#define FileResetSeekState target_02098dc0
#define FS_OpenFile target_02098d78
#define FileRead target_02098f14
#define AllocWithFlags target_02002730
/* NAMES END */
struct File {
  unsigned header[9], start, end;
  unsigned tail[7];
};
extern "C" {
extern char gBackupDevice;
void InitFileHandle(File *), RetryCardOperation(void *),
    DC_FlushRange(void *, unsigned), FreeHeapLocked(void *),
    FileResetSeekState(File *);
int FS_OpenFile(File *, const char *),
    FileRead(File *, void *, unsigned);
void *AllocWithFlags(unsigned, int);
}

extern "C" void *ReadFileIntoBuffer(const char *path,
                                                      void *data,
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
