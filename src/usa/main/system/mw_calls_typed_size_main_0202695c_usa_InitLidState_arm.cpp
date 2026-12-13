/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitLidState main_0202695c_usa_InitLidState
/* NAMES END */
#include "wwdiy/scene_manager.h"

/* Sets the lid state's defaults: awake with the screens on, sleep allowed
 * one frame after the lid closes, sound muted around it, the app paused
 * while the screens are off, both backlights noted as on. */
extern "C" void InitLidState(LidState *lid) {
  lid->sleepDelay = 1;
  lid->screensOff = 0;
  lid->awake = 1;
  lid->opened = 0;
  lid->canSuspend = 1;
  lid->powerOffOnClose = 0;
  lid->lcdOff = 0;
  lid->blankOnClose = 0;
  lid->muteSound = 1;
  lid->pauseWhenOff = 1;
  lid->topBacklight = 1;
  lid->bottomBacklight = 1;
}
