/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PowerOnLcdsAfterLid main_02026d78_usa_loadtypes
#define PM_SetLCDPower target_0209c234_a1
#define GX_DispOn target_0208fd80_a0
/* NAMES END */
#include "wwdiy/scene_manager.h"

/* REG_DISPCNT_SUB (LID_SUB_DISPCNT): the retail code's literal is
 * relocated against a symbol at that address, so it is declared as one. */
extern unsigned char target_04001000[];
#define REG_DISPCNT_SUB (*(unsigned int *)target_04001000)

extern int target_0209bb10_a2(int, int);
extern int PM_SetLCDPower(int);
extern void GX_DispOn(void);

/* Powers the LCDs back on after powerOffOnClose turned them off. On
 * success it clears lcdOff, turns the displays on and restores the saved
 * backlights (target_0209bb10_a2, probably PM_SetBackLight) and returns 1;
 * 0 when PM_SetLCDPower fails. */
int PowerOnLcdsAfterLid(LidState *lid)
{
  int result;

  result = PM_SetLCDPower(1);
  if (!(result == 0)) {
    result = 1;
    lid->lcdOff = 0;
    GX_DispOn();
    REG_DISPCNT_SUB |= LID_SUB_DISPLAY_ON;
    if (lid->topBacklight != 0) {
      target_0209bb10_a2(LID_LCD_TOP, LID_BACKLIGHT_ON);
    }
    if (lid->bottomBacklight != 0) {
      target_0209bb10_a2(LID_LCD_BOTTOM, LID_BACKLIGHT_ON);
    }
  }
  else {
    result = 0;
  }
  return result;
}
