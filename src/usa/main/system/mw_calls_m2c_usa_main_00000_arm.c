/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountUtf8Characters main_02001174_usa_m2c
#define HandleIrq2000 main_02001140_usa_m2c
#define HandleVBlankIrq main_02001114_usa_m2c
#define ClearGameAppFrameReady target_02027d28
#define gGameApp target_021a2cd4
/* NAMES END */
typedef unsigned char u8;

void ClearGameAppFrameReady();
extern int target_027e0000;            /* the start of DTCM */
extern void *gGameApp;          /* the application object (GameApp) */

/* The interrupts that have happened, for the system's wait functions. */
#define IRQ_CHECK_FLAGS (*(int *)((u8 *)&target_027e0000 + 0x3FF8))
#define IRQ_VBLANK 0x0001
#define IRQ_BIT13 0x2000

/* The number of characters in a UTF-8 text. Stray continuation bytes are
 * skipped; lead bytes of the old five- and six-byte forms both move on by
 * five. */
int CountUtf8Characters(u8 *text) {
    int count;
    u8 *next;
    u8 lead;

    next = text;
    count = 0;
nextCharacter:
    lead = *next;
    if (lead != 0) {
        if ((unsigned)lead <= 0x7F) {
            count += 1;
            next += 1;
        } else if ((unsigned)lead <= 0xBF) {
            next += 1;
        } else if ((unsigned)lead <= 0xDF) {
            count += 1;
            next += 2;
        } else if ((unsigned)lead <= 0xEF) {
            count += 1;
            next += 3;
        } else if ((unsigned)lead <= 0xF7) {
            count += 1;
            next += 4;
        } else if ((unsigned)lead <= 0xFD) {
            next += 5;
            count += 1;
        } else {
            next += 1;
        }
        goto nextCharacter;
    }
    return count;
}

/* The handler of interrupt 0x2000 that main installs: only notes that it
 * happened. */
void HandleIrq2000(void) {
    IRQ_CHECK_FLAGS = IRQ_CHECK_FLAGS | IRQ_BIT13;
}

/* The VBlank interrupt handler: notes the VBlank, which ends
 * OS_WaitVBlankIntr, and clears the application's frameReady. */
void HandleVBlankIrq(void) {
    IRQ_CHECK_FLAGS = IRQ_CHECK_FLAGS | IRQ_VBLANK;
    ClearGameAppFrameReady(&gGameApp);
}
