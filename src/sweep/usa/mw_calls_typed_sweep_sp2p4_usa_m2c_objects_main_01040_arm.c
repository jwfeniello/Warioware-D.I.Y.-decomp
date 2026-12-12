/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferPendingState main_02023db0_usa_m2c_objects_sweep_sp2p4_args
#define ResetPendingStateCallback main_02023f70_usa_m2c_objects_sweep_sp2p4_args
#define SetPendingStateCallback target_020230f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020c0b30;
extern M2C_UNK target_020c0b38;
extern s32 SetPendingStateCallback();

s32 ResetTransferPendingState(void *arg0) {
    SetPendingStateCallback(arg0, M2C_FIELD(&target_020c0b38, const Copy2 *, 0x0));
    M2C_FIELD(arg0, s8 *, 0xF6D) = 0;
    M2C_FIELD(arg0, s8 *, 0xF8D) = 0;
    M2C_FIELD(arg0, s8 *, 0xF8C) = 0;
    return 1;
}

s32 ResetPendingStateCallback(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xF67) = 0;
    SetPendingStateCallback(arg0, M2C_FIELD(&target_020c0b30, const Copy2 *, 0x0));
    return 1;
}

