/* CARD_CONTROL of wwdiy/system.h without `volatile`: the retail loop reads
 * the register as an ordinary word. */
#define CARD_CONTROL_WORD (*(int *)0x040001A4)
#define CONTROL_START 0xA0800000           /* start, no data to move */
#define CONTROL_BUSY 0x80000000

int WriteCardCommand(unsigned char, unsigned char);

/* Sends a card command that moves no data and waits for its end; `flags` is
 * or-ed into the control register. Returns 0 when the command could not be
 * written. */
int SendCardCommandWaitIdle(unsigned char command, int flags) {
    if (WriteCardCommand(command, 0) == 0) {
        return 0;
    }
    CARD_CONTROL_WORD = flags | CONTROL_START;
    do {

    } while (CARD_CONTROL_WORD & CONTROL_BUSY);
    return 1;
}
