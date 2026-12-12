/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundParamsLocked main_0208f148_usa_context
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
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


 SetIrqDisableBit();
extern s32 DisableIrq();
extern u32 target_020c7bd0;

void SetSoundParamsLocked(s32 arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = DisableIrq();
    M2C_FIELD(&target_020c7bd0, s32 *, 8) = arg0;
    M2C_FIELD(&target_020c7bd0, s32 *, 0xC) = arg1;
    SetIrqDisableBit(temp_r0);
}

