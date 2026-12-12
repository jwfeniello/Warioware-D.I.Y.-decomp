/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LockAndSetup target_0209d464
#define UnlockAndTeardown target_0209d480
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


 LockAndSetup();
 UnlockAndTeardown();
extern void **target_022557d0;

s32 ov030_02241ec8_usa_context(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 9:
        LockAndSetup((s32) M2C_FIELD(target_022557d0, u16 *, 0xE4));
        return 0;
    case 10:
        UnlockAndTeardown((s32) M2C_FIELD(target_022557d0, u16 *, 0xE4));
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

