/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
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


 target_0207fa58();
 OS_LockMutex();
 OS_UnlockMutex();
extern s8 *target_02252768;

void ov030_02213794_usa_m2c(s32 arg0) {
    OS_LockMutex(target_02252768 + 0x11DC);
    M2C_FIELD(target_02252768, s32 *, 0x1000) = arg0;
    OS_UnlockMutex(target_02252768 + 0x11DC);
}

void ov030_0221155c_usa_m2c(void *arg0) {
    target_0207fa58(M2C_FIELD(arg0, s32 *, 0x1124));
}

