#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
extern "C" void InitTextStringBuffer(MenuTextBuffer *);

/* Constructs the scene base's message window: its canvas, frame tilemap,
 * text buffer and sound; no text, the pen at (0, 0), open and not
 * stopped, colour 1. */
extern "C" MessageWindow *InitMessageWindow(MessageWindow *window) {
  ConstructImageBuffer(&window->image);
  ConstructTilemap(&window->tilemap);
  InitTextStringBuffer(&window->text);
  ConstructSoundPlayer(window->sound);
  window->delay = 0;
  window->wait = 0;
  window->speed = 0;
  window->width = 0;
  MessageWindowBits &bits = *MESSAGE_WINDOW_BITS(window);
  bits.stopped = 0;
  bits.open = 1;
  bits.done = 0;
  bits.paused = 0;
  bits.skip = 0;
  window->wide = 0;
  window->unknownB0 = -1;
  window->unknownB4 = -1;
  window->position = 0;
  window->penX = 0;
  window->penY = 0;
  window->color = 1;
  return window;
}
