/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RetryCardCommandB5 main_020038a0_usa_refined
#define CloseCardRead target_02003314
#define SendCardCommandB5 target_020030fc
#define WaitCardReady target_02003274
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;

extern s32 SendCardCommandB5();
extern s32 WaitCardReady();
s32 CloseCardRead();

#define CARD_ERROR_GAVE_UP 5

/* Tries to recover the save chip after an error with card command 0xB5,
 * probably a reset. Not tried again after a step error (0x80 set) or a
 * failed recovery: those leave error 5 and return 0. Returns 1 when the
 * chip becomes ready; else closes the read and sets error 0x95 (command
 * not sent) or 0x84 (no ready status). */
s32 RetryCardCommandB5(void) {
    if ((gCardNand.error == CARD_ERROR_GAVE_UP) || (gCardNand.error & 0x80)) {
        gCardNand.error = CARD_ERROR_GAVE_UP;
        return 0;
    }
    if ((s32) SendCardCommandB5(gCardNand.commandFlags) == 0) {
        CloseCardRead();
        gCardNand.error = 0x95;
        return 0;
    }
    if (WaitCardReady(-1) != 0) {
        return 1;
    }
    CloseCardRead();
    gCardNand.error = 0x84;
    return 0;
}
