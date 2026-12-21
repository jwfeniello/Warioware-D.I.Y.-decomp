#include "wwdiy/system.h"
typedef unsigned int u32;
extern u32 SendCardCommandWaitIdle(u32 command, u32 flags);

/* Opens a read of the save chip at `address` (card command 0xB2 with the
 * address in 128 KB blocks, shifted into bits 9-23). */
u32 SendCardReadCommand(u32 address, u32 flags) {
    return SendCardCommandWaitIdle(CARD_CMD_SET_READ_ADDRESS | (((address >> 17) << 9) & 0xfffe00u), flags);
}
