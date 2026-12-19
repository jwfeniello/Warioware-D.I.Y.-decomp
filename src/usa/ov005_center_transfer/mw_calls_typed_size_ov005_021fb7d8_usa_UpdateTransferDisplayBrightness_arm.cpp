/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DimBehindWindow ov005_021fb7d8_usa_UpdateTransferDisplayBrightness
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/center_exchange.h"
/* The main screen's settings beyond ScreenSettings (which starts a little
 * before gScreens, see MenuDisplayWindows in wwdiy/menu_ui.h). */
#define DISPLAY_INT(offset) (*(int *)(display + (offset)))
#define DISPLAY_BYTE(offset) (*(unsigned char *)(display + (offset)))
#define BRIGHTNESS DISPLAY_INT(0x12c)
#define WINDOW_INT(window, edge) DISPLAY_INT(212 + (window) * 16 + (edge) * 4)

/* Each frame while a window is open over the darkened screen (`dimmed`): two
 * display windows cover the screen, with the colour effect off inside, and
 * the brightness moves one step towards `brightness`. Otherwise it only keeps
 * the brightness there is as the one to come back to. */
extern "C" void DimBehindWindow(CenterScene *scene) {
  unsigned char *display = (unsigned char *)gScreens;
  if (!scene->dimmed) {
    scene->brightness = BRIGHTNESS;
    return;
  }
  DISPLAY_INT(284) = 31;                        /* blend: the layer masks */
  DISPLAY_INT(288) = 31;
  WINDOW_INT(0, SCREEN_WINDOW_LEFT) = 0;
  WINDOW_INT(0, SCREEN_WINDOW_TOP) = 0;
  WINDOW_INT(0, SCREEN_WINDOW_RIGHT) = 255;
  WINDOW_INT(0, SCREEN_WINDOW_BOTTOM) = 192;
  DISPLAY_INT(244) = 31;                        /* window 0: every layer, with effects */
  DISPLAY_BYTE(248) = 1;
  WINDOW_INT(1, SCREEN_WINDOW_LEFT) = 1;
  WINDOW_INT(1, SCREEN_WINDOW_TOP) = 0;
  WINDOW_INT(1, SCREEN_WINDOW_RIGHT) = 256;
  WINDOW_INT(1, SCREEN_WINDOW_BOTTOM) = 192;
  DISPLAY_INT(252) = 31;                        /* window 1 the same */
  DISPLAY_BYTE(256) = 1;
  DISPLAY_INT(268) = 31;                        /* outside */
  DISPLAY_BYTE(272) = 0;
  DISPLAY_INT(276) = 3;                         /* both windows on */
  DISPLAY_INT(280) = 2;                         /* blend mode and weights */
  DISPLAY_INT(292) = 16;
  DISPLAY_INT(296) = 0;
  int current = BRIGHTNESS;
  int desired = scene->brightness;
  if (desired > current)
    BRIGHTNESS = current + 1;
  else if (desired < current)
    BRIGHTNESS = current - 1;
}
