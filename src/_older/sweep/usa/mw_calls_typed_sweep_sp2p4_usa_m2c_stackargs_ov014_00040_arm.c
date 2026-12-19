/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gRandom target_01ffe200
#define gGameApp target_021a2cd4
#define NextMicrogameRandomValue target_01ff8024
#define IsComicPanelDrawn target_02032224
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define NULL 0
/* The second word of a 64-bit result: the remainder of RuntimeU32Div. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern M2C_UNK gRandom;
/* data_021a2cd4 + 0x18: a frame counter (IncrementCounter), probably the
 * time spent editing. */
extern M2C_UNK gGameApp;
#define EDIT_FRAMES_OFFSET 0x18
/* RuntimeU32Div: the quotient and, in the second register, the remainder. */
extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue(void *random);
s32 IsComicPanelDrawn(ComicData *comic, s32 panel);

/* Whether `panel` of `comic` is used (proposed IsComicPanelUsed): the comic
 * exists and the panel has a pixel drawn or was started (panelStarted).
 * The scene is not used. */
s32 ov014_021e2330_usa_m2c_stackargs_sweep_sp2p4_byte(ComicHome *home, ComicData *comic, s32 panel) {
    if (comic == NULL) {
        return 0;
    }
    if (IsComicPanelDrawn(comic, panel) != 0) {
        return 1;
    }
    if (comic->panelStarted[panel] != 0) {
        return 1;
    }
    return 0;
}

/* The saving window's message (proposed PickComicSavingMessage): "Saving
 * comic!", or after COMIC_BREAK_FRAMES of editing a random one of the
 * three break reminders. */
s32 ov014_021e268c_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    if (*(u32 *)((u8 *)&gGameApp + EDIT_FRAMES_OFFSET) <= (u32) COMIC_BREAK_FRAMES) {
        return COMIC_MSG_SAVING;
    }
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), COMIC_MSG_BREAK_COUNT)) + COMIC_MSG_BREAK_FIRST;
}
