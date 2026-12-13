/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CardReadStatusByte main_02003068_usa_card_response
#define WaitByLoop target_0200066d
#define SendCardCommandWaitReady target_02002c04
/* NAMES END */
#include "wwdiy/system.h"
extern void WaitByLoop(unsigned int count);
extern int SendCardCommandWaitReady(unsigned int command, unsigned int flags);

#define STATUS_DELAY 0x154         /* BIOS WaitByLoop iterations before the command */

/* Reads the save chip's status byte (card command 0xD6) after a short
 * delay. Returns it (CARD_STATUS_* bits), or -1 when the command cannot
 * be sent. */
int CardReadStatusByte(unsigned int flags) {
    const volatile unsigned int *response = &CARD_DATA;
    WaitByLoop(STATUS_DELAY);
    if (SendCardCommandWaitReady(CARD_CMD_READ_STATUS, flags)) return *response & 0xffu;
    return -1;
}
