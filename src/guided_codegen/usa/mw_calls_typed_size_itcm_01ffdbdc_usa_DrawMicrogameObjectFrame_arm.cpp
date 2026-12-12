/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMicrogameObjectFrame itcm_01ffdbdc_usa_DrawMicrogameObjectFrame
/* NAMES END */
// Sends one object's current frame and screen position to the display, or
// hides it if the object is inactive.
#include "wwdiy/microgame.h"

extern "C" void DrawMicrogameObjectFrame(MicrogameRuntime *s, int obj) {
  if (s->objects[obj].active) {
    int anim, frame, sw, y, x, px, py;
    anim = s->objects[obj].art;
    frame = s->objects[obj].frame;
    sw = s->objects[obj].switchOn;
    // 20.12 to whole pixels, rounding towards minus infinity.
    px = s->objects[obj].x + 0x10000000;
    py = s->objects[obj].y + 0x10000000;
    x = (short)(px / 4096 - 65536);
    y = (short)(py / 4096 - 65536);
    if (s->flipY)
      y = 128 - y;
    if (s->flipX)
      x = 192 - x;
    s->display->drawObject(obj, anim, frame, (short)x, (short)y, sw);
  } else {
    s->display->drawObject(obj, -1, 0, 0, 0, 0);
  }
}
