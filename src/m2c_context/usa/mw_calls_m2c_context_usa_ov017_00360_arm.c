/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRecordSlotAvailable ov017_021ff7a4_usa_context
#define CopyMicrogameObjectData ov017_021ff720_usa_context
#define CopyMicrogameObjectAnimation target_0202faa0
#define ClearObjectAnimationEntry target_0203039c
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


 CopyMicrogameObjectAnimation();
 ClearObjectAnimationEntry();
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
extern s32 target_021a2c64;
extern s32 target_021c5d24;

s32 IsRecordSlotAvailable(void *arg0, s32 arg1) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD((M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + arg1), u8 *, 0xB8FC) != 0) {
        return 1;
    }
    return 0;
}

void CopyMicrogameObjectData(s32 arg0, s32 arg1) {
    ClearObjectAnimationEntry((s32) &target_021b5d24, target_021a2c64, arg1);
    CopyMicrogameObjectAnimation((s32) &target_021b5d24, target_021c5d24, target_021a2c64, target_021a2c64, arg1, arg1);
}

