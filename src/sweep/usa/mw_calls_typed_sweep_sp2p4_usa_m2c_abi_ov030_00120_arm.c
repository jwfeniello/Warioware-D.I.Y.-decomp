/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WakeThreadIfNotDone target_020933e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK WakeThreadIfNotDone();
M2C_UNK target_0220ff60();
extern s32 target_02211430();
extern s8 *target_02252768;

void ov030_02212738_usa_m2c_abi_sweep_sp2p4_natural(void) {
    if (M2C_FIELD(&target_02252768, s8 **, 0) == NULL) {
        return;
    }
    if (M2C_FIELD(&target_02252768, s32 *, 0x14) != 0) {
        target_02211430();
    }
    target_0220ff60();
    if (M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s32 *, 0x1188) != 0) {
        WakeThreadIfNotDone(M2C_FIELD(&target_02252768, s8 **, 0) + 0x111C);
    }
    M2C_FIELD(M2C_FIELD(&target_02252768, s8 **, 0), s32 *, 0x1004) = -7;
}

