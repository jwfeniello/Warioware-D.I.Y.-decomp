/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendCardCommand8B main_020030b4_usa_m2c
#define SendCardCommand85 main_020030a0_usa_m2c
#define SendCardCommand82 main_02003054_usa_m2c
#define ReadCardHeaderMemoryInfo main_02003110_usa_m2c
#define SendCardCommandB5 main_020030fc_usa_m2c
#define SendCardCommand84 main_020030e8_usa_m2c
#define CheckCardTransferArguments main_02003474_usa_m2c
#define RestartCardRead main_02003418_usa_m2c
#define GetCardNandId main_02003a88_usa_m2c
#define GetCardNandError main_02003ab4_usa_m2c
#define gCardNand target_020c94a8
#define CloseCardRead target_02003314
#define SendCardCommandWaitIdle target_02002c48
#define CheckCardNandLayout target_02003178
#define StartCardRead target_02003378
/* NAMES END */
#include "wwdiy/system.h"

void SendCardCommandWaitIdle();
void CheckCardNandLayout();
int CloseCardRead();
int StartCardRead();

/* The game card's header, which the system keeps in shared memory. */
#define CARD_HEADER_AREAS 0x027FFE94       /* + 0x94: the ends of the read-only and save areas */
#define HEADER_AREA(i) (((unsigned short *)CARD_HEADER_AREAS)[i])
#define HEADER_CHIP_SIZE (*((unsigned char *)CARD_HEADER_AREAS - 0x80))  /* + 0x14 */
#define HEADER_ROM_CONTROL (*(int *)((unsigned char *)CARD_HEADER_AREAS - 0x34))  /* + 0x60 */
#define AREA_UNIT_SHIFT 17                 /* areas are counted in 128 KB */

/* CardNandState.error values set here. */
#define ERROR_ARGUMENTS 1
#define ERROR_SEEK 0x83
#define ERROR_CLOSE 0x8E
#define ERROR_STEP 0x80                    /* set in the errors of a failed command */

/* The card commands sent on their own; `flags` is or-ed into the card
 * control register. This one ends an open read (CloseCardRead). */
void SendCardCommand8B(int flags) {
    SendCardCommandWaitIdle(CARD_CMD_8B, flags);
}

/* Before a write; the status bit 0x10 that must follow says that writing is
 * allowed. */
void SendCardCommand85(int flags) {
    SendCardCommandWaitIdle(CARD_CMD_85, flags);
}

/* After each page written (WriteCardPages): programs it into the chip. */
void SendCardCommand82(int flags) {
    SendCardCommandWaitIdle(CARD_CMD_82, flags);
}

/* Takes the layout of the card's NAND chip (the read-only area, the save
 * area, the chip size) and the bus settings from the card header. */
void ReadCardHeaderMemoryInfo(void) {
    int romControl;

    gCardNand.romEnd = HEADER_AREA(0) << AREA_UNIT_SHIFT;
    gCardNand.saveStart = HEADER_AREA(1) << AREA_UNIT_SHIFT;
    gCardNand.capacity = 0x20000 << HEADER_CHIP_SIZE;
    romControl = HEADER_ROM_CONTROL & 0x7F7FFF;
    gCardNand.romControl = romControl;
    gCardNand.commandFlags = romControl & 0x406000;
    CheckCardNandLayout();
}

/* Tries to bring the chip back after an error (RetryCardCommandB5). */
void SendCardCommandB5(int flags) {
    SendCardCommandWaitIdle(CARD_CMD_B5, flags);
}

/* After a write: writing is not allowed again (status bit 0x10 clear). */
void SendCardCommand84(int flags) {
    SendCardCommandWaitIdle(CARD_CMD_84, flags);
}

/* Checks the arguments of a card read or write: `transfer` must be 1-3 or -1
 * (how the words are moved), `offset` and `size` multiples of `unit`, and the
 * range inside the save area. Returns 0 and records the error otherwise;
 * `progress` then tells which check failed. */
int CheckCardTransferArguments(int offset, int size, int transfer, int unit) {
    int mask;

    if (((transfer < 1) || (transfer > 3)) && (transfer != -1)) {
        gCardNand.progress = 2;
        CloseCardRead();
        gCardNand.error = ERROR_ARGUMENTS;
        return 0;
    }
    /* Probably meant as `unit - 1`: as written only odd values are refused. */
    if ((unit - 1) != 0) {
        mask = 1;
    } else {
        mask = 0;
    }
    if (mask & (offset | size)) {
        gCardNand.progress = 0;
        CloseCardRead();
        gCardNand.error = ERROR_ARGUMENTS;
        return 0;
    }
    if (size == 0) {
        gCardNand.progress = 1;
        CloseCardRead();
        gCardNand.error = ERROR_ARGUMENTS;
        return 0;
    }
    if (size + (gCardNand.saveStart + offset) <= gCardNand.capacity) {
        return 1;
    }
    CloseCardRead();
    gCardNand.error = ERROR_ARGUMENTS;
    return 0;
}

/* Ends the open read and starts one at `address`; a read has to be opened
 * again at every 128 KB block. Returns 0 on failure. */
int RestartCardRead(unsigned int address) {
    if (CloseCardRead() == 0) {
        CloseCardRead();
        gCardNand.error = ERROR_CLOSE;
        return 0;
    }
    if (StartCardRead(address) != 0) {
        return 1;
    }
    CloseCardRead();
    gCardNand.error = ERROR_SEEK;
    return 0;
}

/* Copies the 16-byte ID of the card's NAND chip. */
void GetCardNandId(unsigned int *id) {
    id[0] = gCardNand.id[0];
    id[1] = gCardNand.id[1];
    id[2] = gCardNand.id[2];
    id[3] = gCardNand.id[3];
}

/* The card driver's last error; 4 stands for any failed command. */
int GetCardNandError(void) {
    int error;

    error = gCardNand.error;
    if (error & ERROR_STEP) {
        error = 4;
    }
    return error;
}
