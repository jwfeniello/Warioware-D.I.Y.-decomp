/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateDisplayFade main_02011fec_usa_finish_event
#define gScreens target_020c94f4
#define LinearInterpolate target_0200c4b8
#define ClampInt_0201217c target_0201217c
#define TickDisplayObject target_0200df2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/display.h"
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
extern "C" int LinearInterpolate(int time, int start, int end, int from, int to);
extern "C" void TickDisplayObject(DisplayFade *fade, int delta), ClampInt_0201217c(int *value, int min, int max),
    SetControlVisibility(DisplayFade *fade, int visible);

/* CDisplayObjectFade's TICK (vtable slot 4): advances the timer and, while
 * a fade runs, sets the master brightness of the chosen screens: from
 * +-16 to 0 over `duration` frames for DISPLAY_FADE_IN, from 0 to +-16 for
 * DISPLAY_FADE_OUT (-16 when toBlack). When `hold` more frames have passed
 * the fade ends: a fade-in hides the object, the mode returns to none and
 * the `done` callback runs on the receiver. */
extern "C" void UpdateDisplayFade(DisplayFade *fade, int delta) {
  TickDisplayObject(fade, delta);
  if (!fade->mode)
    return;
  int level = 0;
  switch (fade->mode) {
  case DISPLAY_FADE_IN:
    level = LinearInterpolate(fade->object.timer, 0, fade->duration << 12,
                              fade->toBlack ? -DISPLAY_BRIGHTNESS_MAX : DISPLAY_BRIGHTNESS_MAX, 0);
    break;
  case DISPLAY_FADE_OUT:
    level = LinearInterpolate(fade->object.timer, 0, fade->duration << 12, 0,
                              fade->toBlack ? -DISPLAY_BRIGHTNESS_MAX : DISPLAY_BRIGHTNESS_MAX);
    break;
  }
  if (fade->toBlack)
    ClampInt_0201217c(&level, -DISPLAY_BRIGHTNESS_MAX, 0);
  else
    ClampInt_0201217c(&level, 0, DISPLAY_BRIGHTNESS_MAX);
  switch (fade->screens & DISPLAY_FADE_BOTH) {
  case DISPLAY_FADE_MAIN:
    gScreens[SCREEN_MAIN].busy = level;
    break;
  case DISPLAY_FADE_SUB:
    gScreens[SCREEN_SUB].busy = level;
    break;
  case DISPLAY_FADE_BOTH:
    gScreens[SCREEN_MAIN].busy = level;
    gScreens[SCREEN_SUB].busy = level;
    break;
  }
  if (fade->object.timer < ((fade->duration + fade->hold) << 12))
    return;
  if (fade->mode == DISPLAY_FADE_IN) {
    SetControlVisibility(fade, 0);
  }
  fade->mode = DISPLAY_FADE_NONE;
  Receiver *receiver = (Receiver *)fade->object.receiver;
  if (receiver && *(Callback *)&fade->object.done)
    (receiver->*(*(Callback *)&fade->object.done))(fade);
}
