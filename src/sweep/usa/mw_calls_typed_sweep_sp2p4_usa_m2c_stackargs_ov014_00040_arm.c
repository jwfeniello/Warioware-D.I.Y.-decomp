/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRecordSlotUsed ov014_021e2330_usa_m2c_stackargs_sweep_sp2p4_byte
#define PickRandomSceneVariant_021e268c ov014_021e268c_usa_m2c_stackargs_sweep_sp2p4_natural
#define gRandom target_01ffe200
#define NextMicrogameRandomValue target_01ff8024
#define IsComicPanelDrawn target_02032224
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern M2C_UNK gRandom;
extern M2C_UNK target_021a2cd4;
extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue(void *);
s32 IsComicPanelDrawn(void *, M2C_UNK *);

s32 IsRecordSlotUsed(void *arg0, s32 *arg1, s32 arg2) {
    if (arg1 == NULL) {
        return 0;
    }
    if (IsComicPanelDrawn(arg1, (s32 *) arg2) != 0) {
        return 1;
    }
    if (M2C_FIELD((((void *)arg1) + arg2), u8 *, 0x3100) != 0) {
        return 1;
    }
    return 0;
}

s32 PickRandomSceneVariant_021e268c(void) {
    if ((u32) M2C_FIELD(&target_021a2cd4, u32 *, 0x18) <= 0x1A5E0U) {
        return 2;
    }
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), 3)) + 5;
}

