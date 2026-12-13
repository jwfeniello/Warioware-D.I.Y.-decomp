/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseShippedMessage ov016_021e25f0_usa_UpdateControlCallbacks
#define gNoCallback target_020bfc00
#define ResetMenuSoundState target_02005f8c
#define CancelPromptWindow target_020387d4
#define gSound target_020ca010
#define StartDisplayFade target_02012198
/* NAMES END */
#include "wwdiy/ship_screen.h"
extern "C" {
extern SceneCallback gShipCallbacks[], gNoCallback;
extern unsigned char gSound[];  /* the menu music (ResetMenuSoundState) */
void ResetMenuSoundState(unsigned char *, int);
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
  ResetMenuSoundState(gSound, 16);
}
