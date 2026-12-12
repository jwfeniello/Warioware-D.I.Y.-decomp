/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneRuntimeGlobalsA main_02028114_usa_m2c_globals_sweep_sp2p4_natural
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern u8 target_020c0b54;
extern u8 target_021a2b5c;

void ResetSceneRuntimeGlobalsA(void) {
    M2C_FIELD(&target_021a2b5c, s32 *, 0x38) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x3C) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x104) = 0;
    M2C_FIELD(&target_020c0b54, s8 *, 1) = 1;
    M2C_FIELD(&target_021a2b5c, s8 *, 0xB) = 0;
    M2C_FIELD(&target_020c0b54, s8 *, 2) = 1;
    M2C_FIELD(&target_021a2b5c, s8 *, 0xC) = 0;
    M2C_FIELD(&target_020c0b54, s32 *, 0x10) = 1;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xA8) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x80) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x84) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x120) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x168) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x164) = 0;
}

