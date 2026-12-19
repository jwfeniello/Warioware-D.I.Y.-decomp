/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetReceiveBuffer ov005_02202904_usa_GetTransferBuffer
#define gSaveManager target_021a2d24
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" unsigned char gSaveManager[];
#define RECEIVE_BUFFER 0x13000         /* SaveManager.workBuffers[1] */

/* The buffer a creation is received in, and its size for the kind. */
extern "C" unsigned char *GetReceiveBuffer(CenterScene *scene, int kind, int *size) {
  unsigned char *buffer = 0;
  int bytes = 0;
  unsigned char *manager = gSaveManager;
  switch (kind) {
  case SAVE_KIND_GAME:
    buffer = manager + RECEIVE_BUFFER;
    bytes = 0x10000;
    break;
  case SAVE_KIND_RECORD:
    buffer = manager + RECEIVE_BUFFER;
    bytes = 0x2000;
    break;
  case SAVE_KIND_COMIC:
    buffer = manager + RECEIVE_BUFFER;
    bytes = 0x3800;
    break;
  }
  if (size)
    *size = bytes;
  return buffer;
}
