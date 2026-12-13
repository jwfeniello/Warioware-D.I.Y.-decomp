/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleOpenLid main_02026c6c_usa_HandleOpenLid
#define PM_SetBackLight target_0209bb10
#define PowerOnLcdsAfterLid target_02026d78
#define ForwardLidCall_02006238 target_02006238
#define GX_DispOn target_0208fd80
/* NAMES END */
#include "wwdiy/scene_manager.h"
extern "C" {
int PowerOnLcdsAfterLid(LidState *);
void ForwardLidCall_02006238(SoundSystem *, int);
void GX_DispOn(), PM_SetBackLight(int, int);
}

/* The lid is open. If the screens were only turned off, turns them back on:
 * powers the LCDs on (lcdOff) or switches the displays and the saved
 * backlights on (blankOnClose). Once that worked and the game was not
 * awake, marks it awake for this frame (opened) and unmutes the sound. */
extern "C" void HandleOpenLid(LidState *lid) {
  int ready = 1;
  if (lid->screensOff && lid->sleepDelay == LID_SHOW_SCREENS) {
    if (lid->lcdOff)
      ready = PowerOnLcdsAfterLid(lid);
    else if (lid->blankOnClose) {
      GX_DispOn();
      *(volatile unsigned *)LID_SUB_DISPCNT |= LID_SUB_DISPLAY_ON;
      if (lid->topBacklight)
        PM_SetBackLight(LID_LCD_TOP, LID_BACKLIGHT_ON);
      if (lid->bottomBacklight)
        PM_SetBackLight(LID_LCD_BOTTOM, LID_BACKLIGHT_ON);
    }
  }
  if (ready && !lid->awake) {
    lid->screensOff = 0;
    lid->opened = !lid->awake;
    lid->awake = 1;
    if (lid->muteSound)
      ForwardLidCall_02006238(&gSound, 0);
  }
}
