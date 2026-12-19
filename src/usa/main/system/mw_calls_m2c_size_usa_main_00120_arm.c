/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadCardWithRetry main_02003928_usa_m2c
#define ReadCardNandStatusBits main_02003acc_usa_m2c
#define gCardNand target_020c94a8
#define CloseCardRead target_02003314
#define ReadCardSector target_02002cf0
#define CardReadStatusByte target_02003068
#define OpenCardReadIfClosed target_020033c8
#define RestartCardRead target_02003418
#define CheckCardTransferArguments target_02003474
/* NAMES END */
#include "wwdiy/system.h"

int CloseCardRead();
int ReadCardSector();
int CardReadStatusByte();
int OpenCardReadIfClosed();
int RestartCardRead();
int CheckCardTransferArguments();

/* CardNandState.error values set here. */
#define ERROR_FAILED 5                 /* a call after a failed command */
#define ERROR_STEP 0x80                /* set in the errors of a failed command */
#define ERROR_STATUS 0x85
#define ERROR_READ 0x8D
#define ERROR_CLOSE 0x8E
#define CARD_BLOCK_MASK 0x1FFFF        /* 128 KB blocks */

/* Reads `size` bytes (a multiple of 512) from `offset` of the save area into
 * `dest`, one 512-byte sector after the other; `transfer` picks how the words
 * are moved (ReadCardSector). `progress` rises by 0x10 a sector and ends as
 * the address of the last sector read. Returns 0 on failure and leaves the
 * reason in `error`. */
int ReadCardWithRetry(int dest, int offset, int size, int transfer) {
    int bytesLeft;
    int out;
    unsigned int address;

    out = dest;
    bytesLeft = size;
    if ((gCardNand.error == ERROR_FAILED) || (gCardNand.error & ERROR_STEP)) {
        gCardNand.error = ERROR_FAILED;
        return 0;
    }
    if (CheckCardTransferArguments(offset, bytesLeft, transfer, CARD_SECTOR_SIZE) == 0) {
        return 0;
    }
    address = gCardNand.saveStart + offset;
    if (OpenCardReadIfClosed(address) == 0) {
        gCardNand.progress = 0;
        return 0;
    }
    gCardNand.progress = 0;
nextSector:
    gCardNand.progress = gCardNand.progress + 0x10;
    if (ReadCardSector(address, out, transfer, gCardNand.romControl) == 0) {
        CloseCardRead();
        gCardNand.error = ERROR_READ;
        return 0;
    }
    bytesLeft -= CARD_SECTOR_SIZE;
    if (bytesLeft != 0) {
        address += CARD_SECTOR_SIZE;
        if (!(address & CARD_BLOCK_MASK) && (RestartCardRead(address) == 0)) {
            gCardNand.progress = gCardNand.progress + 1;
            return 0;
        }
        out += CARD_SECTOR_SIZE;
        goto nextSector;
    }
    if (CloseCardRead() != 0) {
        gCardNand.progress = out;
        return 1;
    }
    gCardNand.progress = gCardNand.progress + 2;
    CloseCardRead();
    gCardNand.error = ERROR_CLOSE;
    return 0;
}

/* Reads the chip's status and returns its bits 2-3, or -1 when the chip
 * reports an error or an earlier command failed. RetryCardOperation repeats
 * its recovery until they are 0. */
int ReadCardNandStatusBits(void) {
    int bits;
    unsigned int status;

    if ((gCardNand.error == ERROR_FAILED) || (gCardNand.error & ERROR_STEP)) {
        gCardNand.error = ERROR_FAILED;
        return -1;
    }
    status = CardReadStatusByte(gCardNand.commandFlags);
    gCardNand.status = status;
    if (!(status & CARD_STATUS_ERROR)) {
        bits = (status >> 2) & 3;
        gCardNand.statusBits = bits;
        return bits;
    }
    CloseCardRead();
    gCardNand.error = ERROR_STATUS;
    return -1;
}
