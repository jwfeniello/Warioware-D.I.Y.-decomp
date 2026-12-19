/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PMi_SetLCDPower main_0209c01c_usa_width
#define PMi_Work target_021d66cc
#define SVC_WaitByLoop target_02094bdc
#define PMi_SetAmp target_0209bc38
#define OS_WaitVBlankIntr target_02094be8
#define PMi_SetLED target_0209ba54
#define PMi_SetLEDAsync target_0209b9f0
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern PMWork PMi_Work;
extern void SVC_WaitByLoop(u32 count);
extern u32 PMi_SetLED(u32 pattern);
extern u32 PMi_SetLEDAsync(u32 pattern, void (*callback)(u32, void *), void *arg);
extern u32 PMi_SetAmp(int on);
extern void OS_WaitVBlankIntr(void);

#define PM_RETRY_WAIT 0xA3A47
#define REG_POWCNT REG16(0x04000304)
#define SHARED_VBLANK_COUNT REG32(0x027FFC3C)
#define LCD_MINIMUM_OFF 7          /* frames the screens have to stay off */
#define LCD_MINIMUM_ON 2

/* Sets the power light unless `led` is 0, waiting for it if `wait`. A macro,
 * because it is in the code twice. */
#define SET_LED(led, wait) \
    if (led != 0) { \
        if (wait) { \
            while (PMi_SetLED(led) != 0) { \
                SVC_WaitByLoop(PM_RETRY_WAIT); \
            } \
        } else { \
            while (PMi_SetLEDAsync(led, NULL, NULL) != 0) { \
                SVC_WaitByLoop(PM_RETRY_WAIT); \
            } \
        } \
    }

/* Switches both screens on or off, with the power light and the microphone's
 * amplifier. They must not come on again at once: then nothing happens and the
 * result is FALSE, unless `force` is set. */
BOOL PMi_SetLCDPower(BOOL on, u32 led, BOOL force, BOOL waitForLed) {
    if (on != FALSE) {
        if (on == TRUE) {
            if (!force && SHARED_VBLANK_COUNT - PMi_Work.lcdOffCount <= LCD_MINIMUM_OFF) {
                return FALSE;
            }
            SET_LED(led, waitForLed)
            REG_POWCNT |= 1;
            while (PMi_SetAmp(PMi_Work.amp) != 0) {
                SVC_WaitByLoop(PM_RETRY_WAIT);
            }
        }
    } else {
        while (PMi_SetAmp(FALSE) != 0) {
            SVC_WaitByLoop(PM_RETRY_WAIT);
        }
        if (SHARED_VBLANK_COUNT - PMi_Work.lcdOnCount <= LCD_MINIMUM_ON) {
            OS_WaitVBlankIntr();
            OS_WaitVBlankIntr();
        }
        REG_POWCNT &= ~1;
        PMi_Work.lcdOffCount = SHARED_VBLANK_COUNT;
        SET_LED(led, waitForLed)
    }
    return TRUE;
}
