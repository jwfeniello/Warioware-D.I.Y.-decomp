/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferBuffer_02202904 ov005_02202904_usa_GetTransferBuffer
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 gSaveManager[];

extern "C" u8 *GetTransferBuffer_02202904(void *, int mode,
                                                    int *length) {
  u8 *ptr = 0;
  int size = 0;
  u8 *storage = gSaveManager;
  switch (mode) {
  case 0:
    ptr = storage + 0x13000;
    size = 0x10000;
    break;
  case 1:
    ptr = storage + 0x13000;
    size = 0x2000;
    break;
  case 2:
    ptr = storage + 0x13000;
    size = 0x3800;
    break;
  }
  if (length)
    *length = size;
  return ptr;
}
