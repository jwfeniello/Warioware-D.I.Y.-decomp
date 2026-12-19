/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSendBuffer ov005_0220298c_usa_GetTransferBuffer
#define gSaveManager target_021a2d24
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" unsigned char gSaveManager[];
#define SEND_BUFFER 0x3000             /* SaveManager.workBuffers[0], where creations are loaded */

/* The buffer a creation is sent from, and its size for the kind. */
extern "C" unsigned char *GetSendBuffer(CenterScene *scene, int kind, int *size) {
  unsigned char *buffer = 0;
  int bytes = 0;
  unsigned char *manager = gSaveManager;
  switch (kind) {
  case SAVE_KIND_GAME:
    buffer = manager + SEND_BUFFER;
    bytes = 0x10000;
    break;
  case SAVE_KIND_RECORD:
    buffer = manager + SEND_BUFFER;
    bytes = 0x2000;
    break;
  case SAVE_KIND_COMIC:
    buffer = manager + SEND_BUFFER;
    bytes = 0x3800;
    break;
  }
  if (size)
    *size = bytes;
  return buffer;
}
