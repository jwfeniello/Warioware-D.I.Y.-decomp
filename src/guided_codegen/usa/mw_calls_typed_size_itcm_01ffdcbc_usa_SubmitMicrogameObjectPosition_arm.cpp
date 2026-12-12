/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SubmitMicrogameObjectPosition itcm_01ffdcbc_usa_SubmitMicrogameObjectPosition
/* NAMES END */
// Draws an object with the given art and frame at its current position.
#include "wwdiy/microgame.h"

extern "C" void SubmitMicrogameObjectPosition(MicrogameRuntime *runtime,
                                                                int obj,
                                                                int art,
                                                                int frame) {
  MicrogameObject *state = &runtime->objects[obj];
  int y, x, px, py, flipX, flipY;
  px = state->x + 0x10000000;
  py = state->y + 0x10000000;
  x = (short)(px / 4096 - 65536);
  y = (short)(py / 4096 - 65536);
  flipY = runtime->flipY;
  flipX = runtime->flipX;
  if (flipY)
    y = 128 - y;
  if (flipX)
    x = 192 - x;
  runtime->display->drawObject(obj, art, frame, (short)x, (short)y, 0);
}
