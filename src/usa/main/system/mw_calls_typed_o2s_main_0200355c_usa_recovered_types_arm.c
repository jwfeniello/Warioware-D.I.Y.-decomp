/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCardData main_0200355c_usa_recovered_types
#define WaitCardReady target_02003274
#define WriteCardPages target_02002efc
#define CheckCardTransferArguments target_02003474
#define OpenCardReadIfClosed target_020033c8_a1
#define SendCardCommand82 target_02003054_a2344212220
#define SendCardCommand85 target_020030a0_a2485757849
#define SendCardCommand84 target_020030e8_a2344212220
#define RestartCardRead target_02003418
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

/* target_02003314_a2 ends an open read and takes no arguments. Some calls
 * here pass one or two (in the registers the retail code has them in),
 * through link names with an arity suffix; they are kept as they are. */
#define CloseCardRead target_02003314
#define CloseCardReadArg1 target_02003314_a1
#define CloseCardReadArgs2 target_02003314_a2
s32 CloseCardReadArg1(s32);
s32 CloseCardReadArgs2(s32, s32);
s32 OpenCardReadIfClosed(s32);
s32 WriteCardPages(u32, s32 *, s32, s32);
s32 SendCardCommand82(s32);
s32 SendCardCommand85(s32, s32);
s32 SendCardCommand84(s32);
s32 WaitCardReady(s32);
s32 CloseCardRead(void);
s32 RestartCardRead(u32);
s32 CheckCardTransferArguments(s32, s32, s32, s32);

#define CARD_BLOCK_SIZE 0x20000    /* 128 KB */
#define PAGE_TRIES 3

/* Writes `length` bytes from `data` to the save area at `offset`, one
 * 2 KB page at a time (offset and length are checked by
 * CheckCardTransferArguments to be page multiples): for each page, command 0x85
 * with a running count in `progress`, the page's data (WriteCardPages),
 * then command 0x82, retried up to 3 times while the status reports
 * CARD_STATUS_FAILED; every 128 KB the read at the next block is
 * reopened. Ends with command 0x84. On success `progress` holds the last
 * page address and 1 is returned; on failure `error` gets a code for the
 * step (0x82-0x8E) and 0 is returned. */
s32 WriteCardData(s32 *data, u32 offset, u32 length, s32 channel) {
    s32 *src;
    s32 count1;
    s32 pageCount;
    s32 count2;
    s32 count3;
    s32 count4;
    s32 address;
    s32 tries;
    u32 size;

    size = length;
    src = data;
    if (CheckCardTransferArguments((s32) offset, (s32) size, channel, CARD_PAGE_SIZE) == 0) {
        return 0;
    }
    address = gCardNand.saveStart + offset;
    if (OpenCardReadIfClosed(address) == 0) {
        gCardNand.progress = 0;
        return 0;
    }
    gCardNand.progress = 0;
next_page:
    pageCount = gCardNand.progress + 0x10;
    gCardNand.progress = pageCount;
    if (SendCardCommand85(gCardNand.commandFlags, pageCount) == 0) {
        CloseCardRead();
        gCardNand.error = 0x87;
        return 0;
    }
    if (WaitCardReady(-1) == 0) {
        CloseCardRead();
        gCardNand.error = 0x84;
        return 0;
    }
    if (!(gCardNand.status & CARD_STATUS_10)) {
        count1 = gCardNand.progress + 1;
        gCardNand.progress = count1;
        CloseCardReadArg1(count1);
        gCardNand.error = 0x8B;
        return 0;
    }
    tries = PAGE_TRIES;
    while (tries != 0) {
        if (WriteCardPages((u32) address, src, channel, gCardNand.commandFlags) == 0) {
            CloseCardRead();
            gCardNand.error = 0x89;
            return 0;
        }
        if (WaitCardReady(-1) == 0) {
            count2 = gCardNand.progress + 1;
            gCardNand.progress = count2;
            CloseCardReadArgs2((s32) &gCardNand, count2);
            gCardNand.error = 0x84;
            return 0;
        }
        if (SendCardCommand82(gCardNand.commandFlags) != 1) {
            CloseCardRead();
            gCardNand.error = 0x8C;
            return 0;
        }
        if (WaitCardReady(-1) == 0) {
            count3 = gCardNand.progress + 2;
            gCardNand.progress = count3;
            CloseCardReadArgs2((s32) &gCardNand, count3);
            gCardNand.error = 0x84;
            return 0;
        }
    if (!(gCardNand.status & CARD_STATUS_FAILED)) break;
    tries--;
    }

    if (tries == 0) {
        count4 = gCardNand.progress + 1;
        gCardNand.progress = count4;
        CloseCardReadArgs2((s32) &gCardNand, count4);
        gCardNand.error = 0x8C;
        return 0;
    }
    size -= CARD_PAGE_SIZE;
    if (size != 0) {
        address += CARD_PAGE_SIZE;
        if (!(address & (CARD_BLOCK_SIZE - 1)) && (RestartCardRead((u32) address) == 0)) {
            gCardNand.progress = (s32) (gCardNand.progress + 1);
            return 0;
        }
        src = (void *)((u8 *)src + CARD_PAGE_SIZE);
        goto next_page;
    }
    if (SendCardCommand84(gCardNand.commandFlags) == 0) {
        gCardNand.progress = 0;
        CloseCardReadArgs2((s32) &gCardNand, 0);
        gCardNand.error = 0x88;
        return 0;
    }
    if (WaitCardReady(-1) == 0) {
        gCardNand.progress = 3;
        CloseCardReadArgs2((s32) &gCardNand, 3);
        gCardNand.error = 0x84;
        return 0;
    }
    if (gCardNand.status & CARD_STATUS_10) {
        gCardNand.progress = 1;
        CloseCardReadArgs2((s32) &gCardNand, 1);
        gCardNand.error = 0x88;
        return 0;
    }
    if (CloseCardRead() != 0) {
        gCardNand.progress = address;
        return 1;
    }
    gCardNand.progress = 2;
    CloseCardReadArgs2((s32) &gCardNand, 2);
    gCardNand.error = 0x8E;
    return 0;
}
