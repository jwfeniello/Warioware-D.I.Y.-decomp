/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SubmitMicrogameObjectPosition itcm_01ffdcbc_usa_SubmitMicrogameObjectPosition
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// Draws an object with the given art and frame at its current position,
// with the switch off and whether or not the object is active.
extern "C" void SubmitMicrogameObjectPosition(MicrogameRuntime *runtime,
                                              int obj, int art, int frame) {
  MicrogameObject *state = &runtime->objects[obj];
  int y, x, px, py, flipX, flipY;
  // 20.12 to whole pixels, rounding towards minus infinity.
  px = state->x + MICROGAME_PIXEL_BIAS;
  py = state->y + MICROGAME_PIXEL_BIAS;
  x = (short)(px / 4096 - 65536);
  y = (short)(py / 4096 - 65536);
  flipY = runtime->flipY;
  flipX = runtime->flipX;
  if (flipY)
    y = MICROGAME_PLAY_HEIGHT - y;
  if (flipX)
    x = MICROGAME_PLAY_WIDTH - x;
  runtime->display->drawObject(obj, art, frame, (short)x, (short)y, 0);
}
