/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PickSavingMessage ov013_021e20ac_usa_m2c_stackargs_sweep_sp2p4_natural
#define gRandom target_01ffe200
#define gGameApp target_021a2cd4
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
#include "wwdiy/record_home.h"

typedef unsigned int u32;
typedef unsigned long long u64;
/* The high word of a 64-bit result: the remainder of a runtime division. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern int gRandom;
/* A play time counter (frames) at +0x18; layout unknown. */
extern int gGameApp;
/* RuntimeU32Div (0x020b4174) declared to return both registers: quotient
 * and remainder. */
extern u64 target_020b4174_pair();
int NextMicrogameRandomValue(void *);

/* The message of the saving window: "Saving record!" (bank 0), or once
 * the play time counter passed half an hour, one of the three break
 * reminders at random. */
int PickSavingMessage(void) {
    if (*(u32 *)((unsigned char *)&gGameApp + 0x18) <= RECORD_HOME_BREAK_TIME) {
        return RECORD_HOME_MSG_SAVING;
    }
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), RECORD_HOME_BREAK_MESSAGES))
        + RECORD_HOME_MSG_FIRST_BREAK;
}
