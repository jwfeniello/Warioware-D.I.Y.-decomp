/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PickJobSavingMessage ov015_021e13b8_usa_m2c_stackargs_sweep_sp2p4_natural
#define gRandom target_01ffe200
#define gGameApp target_021a2cd4
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
#include "wwdiy/job_editor.h"
/* The second word of a 64-bit result: the remainder of the division
 * helper (r1). */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

/* The random state (RandomState in wwdiy/microgame.h). */
extern int gRandom;
/* Word 0x18 of this object probably counts the frames of the session:
 * compared with JOB_BREAK_FRAMES. */
extern unsigned char gGameApp[];
/* The division helper; returns quotient and remainder. */
extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue(void *);

/* Picks the message of the saving prompt: "Saving job!" (JOB_MSG_SAVING),
 * or after JOB_BREAK_FRAMES one of the three break messages at random. */
s32 PickJobSavingMessage(void) {
    if (*(u32 *)(gGameApp + 0x18) <= JOB_BREAK_FRAMES) {
        return JOB_MSG_SAVING;
    }
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), JOB_MSG_BREAK_COUNT)) + JOB_MSG_BREAK_FIRST;
}
