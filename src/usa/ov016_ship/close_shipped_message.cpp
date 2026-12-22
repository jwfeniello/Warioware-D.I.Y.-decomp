#include "wwdiy/ship_screen.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
extern unsigned char gSound[];  /* the menu music (StopMusic) */
}

/* SHIP_CB_MESSAGE_DONE, the timer's `done` after the shipped message:
 * closes the prompt window (CancelPromptWindow), fades out to
 * SHIP_CB_RETURN (back to the scene below) and fades the menu music. */
extern "C" void CloseShippedMessage(ShipScreen *ship,
                                                ShipWidget *timer) {
  CancelPromptWindow(ship);
  timer->step = gNoCallback;
  timer->done = gNoCallback;
  StartDisplayFade(&ship->fade, SCENE_FADE_OUT, SHIP_FADE_FRAMES, 1, 1);
  SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_RETURN);
  StopMusic(gSound, 16);
}
