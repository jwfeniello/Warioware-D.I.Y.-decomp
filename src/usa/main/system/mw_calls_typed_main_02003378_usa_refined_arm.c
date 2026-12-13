/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCardRead main_02003378_usa_refined
#define SendCardReadCommand target_020030c8
#define WaitCardReady target_02003274
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;

extern s32 SendCardReadCommand();
extern s32 WaitCardReady();

/* Opens a read of the save chip at `address` (SendCardReadCommand) and
 * waits for the chip; does nothing and returns 1 when a read is already
 * open. Returns 0 when the command cannot be sent. */
s32 StartCardRead(u32 address) {
    if (gCardNand.readOpen == 1) {
        return 1;
    }
    if ((s32) SendCardReadCommand(address, gCardNand.commandFlags) == 0) {
        return 0;
    }
    gCardNand.readOpen = 1;
    gCardNand.readAddress = address;
    return WaitCardReady(-1);
}
