/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TurnScreensOffForLid main_02026b84_usa_field_widths
#define RetryCardOperation target_020076b4
#define PM_GetBackLight target_0209bc84
#define PM_SetLCDPower target_0209c234
#define gBackupDevice target_0219f920
#define ForwardLidCall_02006238 target_02006238
/* NAMES END */
#include "wwdiy/scene_manager.h"

/* REG_DISPCNT_SUB (LID_SUB_DISPCNT): the retail code's literal is
 * relocated against a symbol at that address, so it is declared as one. */
extern unsigned char target_04001000[];
#define REG_DISPCNT_SUB (*(unsigned int *)target_04001000)

extern int RetryCardOperation();
extern int target_0209bb10();
extern int PM_GetBackLight();
extern int PM_SetLCDPower();
extern unsigned char gBackupDevice[];
extern void ForwardLidCall_02006238();
extern void target_0208fd44();

/* Turns the screens off without sleeping (powerOffOnClose or blankOnClose
 * with the lid closed): lets the card work finish, mutes the sound, saves
 * the backlight states and switches both backlights off
 * (target_0209bb10, probably PM_SetBackLight), turns the displays off
 * (target_0208fd44, probably GX_DispOff, and the sub engine's
 * display bit), and with powerOffOnClose also powers the LCDs off. */
void TurnScreensOffForLid(LidState *lid)
{
  int bottomOn;
  int topOn;

  RetryCardOperation(gBackupDevice);
  if (lid->muteSound) {
    ForwardLidCall_02006238(&gSound, 1);
  }
  if (PM_GetBackLight(&topOn, &bottomOn) == 0) {
    lid->topBacklight = topOn == 1;
    lid->bottomBacklight = bottomOn == 1;
    target_0209bb10(LID_LCD_ALL, LID_BACKLIGHT_OFF);
  }
  else {
    lid->topBacklight = 0;
    lid->bottomBacklight = 0;
  }
  target_0208fd44();
  REG_DISPCNT_SUB &= ~LID_SUB_DISPLAY_ON;
  if (lid->powerOffOnClose) {
    PM_SetLCDPower(0);
    lid->lcdOff = 1;
  }
  lid->screensOff = 1;
  lid->awake = 0;
}
