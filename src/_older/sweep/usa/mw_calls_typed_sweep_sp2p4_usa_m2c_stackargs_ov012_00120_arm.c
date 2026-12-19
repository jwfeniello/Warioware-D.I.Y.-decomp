/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PickMakerSavingMessage ov012_021e9da8_usa_m2c_stackargs_sweep_sp2p4_natural
#define gRandom target_01ffe200
#define gGameApp target_021a2cd4
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern M2C_UNK gRandom;
extern M2C_UNK gGameApp;
extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue(void *);

/* data_021a2cd4: a main-binary block; its word at +0x18 counts frames
 * (compared with 30 minutes here). */
#define PLAY_TIME_FRAMES 0x18
#define THIRTY_MINUTES (30 * 60 * 60)  /* 0x1A5E0 frames */

/* Returns 0 until the frame count passes 30 minutes, then 5, 6 or 7 at
 * random (the remainder of the division helper, read from r1). */
s32 PickMakerSavingMessage(void) {
    if ((u32) M2C_FIELD(&gGameApp, u32 *, PLAY_TIME_FRAMES) <= (u32) THIRTY_MINUTES) {
        return 0;
    }
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), 3)) + 5;
}
