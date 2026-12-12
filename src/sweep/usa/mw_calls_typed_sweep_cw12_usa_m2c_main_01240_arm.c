/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneRuntimeFieldsA main_020282f0_usa_m2c_sweep_cw12_natural
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020c0b54;
extern M2C_UNK target_021a2b5c;

void ResetSceneRuntimeFieldsA(void) {
    M2C_FIELD(&target_020c0b54, s32 *, 0x24) = 3;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x7C) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x24) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x74) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x28) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x6C) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 3) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 9) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x34) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x5C) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x54) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 0x18) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xD0) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xE0) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xFC) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x118) = 0;
}

