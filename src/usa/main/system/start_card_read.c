#include "wwdiy/system.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned int u32;
typedef int s32;

extern s32 SendCardReadCommand();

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
