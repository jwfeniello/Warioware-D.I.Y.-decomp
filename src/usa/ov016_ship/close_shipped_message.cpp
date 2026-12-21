#include "wwdiy/ship_screen.h"
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
extern unsigned char gSound[];  /* the menu music (StopMusic) */
void StopMusic(unsigned char *, int);
void StartDisplayFade(SceneFade *, int, int, int, int);
void CancelPromptWindow(ShipScreen *);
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
